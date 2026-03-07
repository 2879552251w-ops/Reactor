#include "Connection.h"
#include "Channel.h"
#include "Current_Thread.h"

Connection::Connection(EventLoop*loop,std::unique_ptr<Socket> sock)
    :loop_(loop),
    connsock_(std::move(sock)),
    disconnect_(false),
    connchannel_(new Channel(loop_,connsock_->fd()))
{
    //printf("Conn in thread:%d\n",current_thread::getcurid());
    connchannel_->tie(shared_from_this()); //may be deleted in the dispather
    printf("connection create %s",lasttime_.tostring().data());
    connchannel_->setreadcallback([this]
    {
        char buffer[1024];      
        while (true)             // 由于使用非阻塞IO，一次读取buffer大小数据，直到全部的数据读取完毕。
        { 
            bzero(&buffer, sizeof(buffer));
            ssize_t nread = read(this->fd(), buffer, sizeof(buffer));
            if (nread > 0)      // 成功的读取到了数据。
            {
                inputBuf_.append(buffer,nread);  
            } 
            else if (nread == -1 && errno == EINTR) // 读取数据的时候被信号中断，继续读取。
            {  
                continue;
            } 
            else if (nread == -1 && ((errno == EAGAIN) || (errno == EWOULDBLOCK))) // 全部的数据已读取完毕。
            {
                //printf("recv(eventfd=%d):%s\n",fd(),inputBuf_.data());
                std::string message;
                while(inputBuf_.peekmessage(message))
                {
                    lasttime_=TimeStamp();
                    printf("Connection recv message at%s\n",lasttime_.tostring().data());
                    if(onmessagecallback_) onmessagecallback_(shared_from_this(),std::move(message));
                    else printf("tcp server fail\n");
                }
                return;
            } 
            else if (nread == 0)  // 客户端连接已断开。
            { 
                connchannel_->remove();
                closecallback_(shared_from_this());
                break;
            }
        } 
    });
    connchannel_->setwritecallback([this]
    {
        int nwrite=::write(fd(),outputBuf_.data(),outputBuf_.size());
        if(nwrite>0) outputBuf_.erase(0,nwrite);
        if(outputBuf_.size()==0)
        {
            connchannel_->disablewriting();
            if(writecompletecallback_) writecompletecallback_(shared_from_this());
        }
    });
    connchannel_->useet();
    connchannel_->enablereading();
    connchannel_->setclosecallback([this]
    {
        disconnect_=true;
        connchannel_->remove();
        closecallback_(shared_from_this());
    });
    connchannel_->seterrorcallback([this]
    {
        disconnect_=true;
        connchannel_->remove();
        closecallback_(shared_from_this());
    });
}

Connection::~Connection()
{
    printf("Connection 析构\n");
}

int Connection::fd() {return connsock_->fd();}
std::string Connection::ip() {return connsock_->ip();}
uint16_t Connection::port() {return connsock_->port();}

void Connection::setclosecallback(std::function<void(spConnection)> fn)
{
    closecallback_=fn;
}
void Connection::seterrorcallback(std::function<void(spConnection)> fn)
{
    errorcallback_=fn;
}
void Connection::setonmessagecallback(std::function<void(spConnection,std::string&&)>fn)
{
    onmessagecallback_=fn;
}
void Connection::setwritecompletecallback(std::function<void(spConnection)> fn)
{
    writecompletecallback_=fn;
}

void Connection::send(std::string&& message)
{
    auto sp = std::make_shared<std::string>(std::move(message));
    spConnection self = shared_from_this();
    loop_->runinloop([self, sp]() {
        self->sendinloop(std::move(*sp)); // move string
    });
}

void Connection::sendinloop(std::string&& message)
{
    if(disconnect_) return;
    ssize_t nsend = 0;
    outputBuf_.appendwithhead(message);
    // 只在缓冲区为空时尝试直接发送（不检查是否在writing）
    if (outputBuf_.size() == 0 && !connchannel_->iswriting()) {
        nsend = ::send(fd(), message.data(), message.size(), 0);
        if (nsend >= 0) {
            if (static_cast<size_t>(nsend) < message.size()) {
                // 部分发送，继续处理
            } else {
                // 全部发送完成
                if(writecompletecallback_) writecompletecallback_(shared_from_this());
                return;
            }
        } else {
            nsend = 0;  // 发送出错，当作0字节发送处理
            if (errno != EWOULDBLOCK) {
                // 处理真实错误
                return;
            }
        }
    }
    
    // 统一处理：有剩余数据需要缓冲
    if (static_cast<size_t>(nsend) < message.size()) {
        outputBuf_.append(message.data() + nsend, message.size() - nsend);
        if (!connchannel_->iswriting()) {
            connchannel_->enablewriting();
        }
    }
}