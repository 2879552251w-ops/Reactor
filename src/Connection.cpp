#include "Connection.h"

Connection::Connection(EventLoop* loop,std::unique_ptr<Socket> clientsock)
            :loop_(loop),clientsock_(std::move(clientsock)),disconnect_(false),clientchannel_(new Channel(loop_,clientsock_->fd()))
{
    clientchannel_->setreadcallback(std::bind(&Connection::onmessage,this));
    clientchannel_->setclosecallback(std::bind(&Connection::closecallback,this));
    clientchannel_->seterrorcallback(std::bind(&Connection::errorcallback,this));
    clientchannel_->setwritecallback(std::bind(&Connection::writecallback,this));
    clientchannel_->useET();
    clientchannel_->enablereading();
}

Connection::~Connection()
{
}

std::string Connection::ip() const
{
    return clientsock_->ip();
}
uint16_t Connection::port() const
{
    return clientsock_->port();
} 
int Connection::fd() const     //返回fd
{
    return clientsock_->fd();
}

void Connection::closecallback()   //处理关闭的回调函数
{
    disconnect_=true;
    clientchannel_->remove();
    closecallback_(shared_from_this());
}
void Connection::errorcallback()   //处理错误的回调函数
{
    disconnect_=true;
    clientchannel_->remove();
    errorcallback_(shared_from_this());
}
void Connection::setonmessagecallback(std::function<void(spConnection,std::string&)>fn)  //设置处理报文的回调函数  
{
    onmessagecallback_=fn;
}
void Connection::onmessage()                       //处理对端发送过来的消息
{
    char buffer[1024];
    while (true)             // 由于使用非阻塞IO，一次读取buffer大小数据，直到全部的数据读取完毕。   
    {    
        bzero(&buffer, sizeof(buffer));
        ssize_t nread = read(fd(), buffer, sizeof(buffer));
        if (nread > 0)      // 成功的读取到了数据。
        {
            inputbuffer_.append(buffer,nread);
        } 
        else if (nread == -1 && ((errno == EAGAIN) || (errno == EWOULDBLOCK))) // 全部的数据已读取完毕。
        {
            std::string message;
            while(inputbuffer_.pickmessage(message))
            {
                ///////////////////////////////////////////////////
                //printf("Message (eventfd=%d):%s\n",fd(),message.c_str());
                lastatime_=Timestamp::now();  //更新Connection的时间戳
                //std::cout<<"lastatime="<<lastatime_.tostring()<<std::endl;
                //经过复杂的运算处理
                onmessagecallback_(shared_from_this(),message);
            }
            break;
        } 
        else if (nread == -1 && errno == EINTR) // 读取数据的时候被信号中断，继续读取。
        {  
            continue;
        } 
        else if (nread == 0)  // 客户端连接已断开。
        {  
            closecallback();
            break;
        }
    } 
}
void Connection::send(const char*data,size_t size)
{
    if(disconnect_==true) {printf("客户端连接已断开，send()直接返回\n");return;}

    std::shared_ptr<std::string> message(new std::string(data,size));    
    if(loop_->isinloopthread()) //判断当前线程是否为事件循环的线程（IO线程）
    {
        //如果是io线程直接写发送缓冲区，并注册写事件
        //printf("IO线程直接send");
        sendinloop(message);
    }
    else
    {
        //如果不是io线程，调用EventLoop::queueinloop(),把sendinloop()交给事件循环线程去执行
        //printf("交给IO线程send\n");
        loop_->queueinloop(std::bind(&Connection::sendinloop,shared_from_this(),message));//必须用share指针，因为Connection和eventloop是关联关系，不是组合关系
    }
}
void Connection::sendinloop(std::shared_ptr<std::string> data)  //如果是io线程，直接调用这个函数，如果是工作线程，把这个函数给io线程的工作队列
{
    outputbuffer_.appendwithsep(data->data(),data->size());   //把需要发送的数据存在connection的发送缓冲区中
    clientchannel_->enablewriting();//注册写事件
}
/*
void Connection::sendinloop(const char* data,size_t size)  //如果是io线程，直接调用这个函数，如果是工作线程，把这个函数给io线程的工作队列
{
    outputbuffer_.appendwithhead(data,size);   //把需要发送的数据存在connection的发送缓冲区中
    clientchannel_->enablewriting();//注册写事件
}
*/
void Connection::writecallback()   //处理写事件的回调函数，供channel回调
{
    int written=::send(fd(),outputbuffer_.data(),outputbuffer_.size(),0);//尝试一次性把缓冲区数据发完
    if(written>0) outputbuffer_.erase(0,written);

    if(outputbuffer_.size()==0) 
    {
        clientchannel_->disablewriting(); //如果数据发完，不再关注写事件
        sendcompletecallback_(shared_from_this());
    }
}


void Connection::setclosecallback(std::function<void(spConnection)>fn)  //设置关闭fd_的回调函数
{
    closecallback_=fn;
}
void Connection::seterrorcallback(std::function<void(spConnection)>fn)  //设置处理错误的回调函数
{
    errorcallback_=fn;
}
void Connection::setsendcompletecallback(std::function<void(spConnection)>fn)
{
    sendcompletecallback_=fn;
}
bool Connection::timeout(time_t now,int val)        //判断TCP是否超时
{
    return now-lastatime_.toint()>val;
}