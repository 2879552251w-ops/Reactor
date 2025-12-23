#include "TcpServer.h"


TcpServer::TcpServer(const std::string &ip,const uint16_t port,int threadnum)
          :threadnum_(threadnum),mainloop_(new EventLoop(true)),acceptor_(mainloop_.get(),ip,port),threadpool_(threadnum_,"IO")
{
    //mainloop_(new EventLoop); //创建主事件循环
    mainloop_->setepolltimeoutcallback(std::bind(&TcpServer::epolltimeout,this,std::placeholders::_1));

    //acceptor_=new Acceptor(mainloop_,ip,port);
    acceptor_.setnewconnectioncb(std::bind(&TcpServer::newconnection,this,std::placeholders::_1));
    
    //threadpool_=new ThreadPool(threadnum_,"IO");
    //创建从事件循环
    for(int i=0;i<threadnum_;i++)
    {
        subloops_.emplace_back(new EventLoop(false,5,10));          //创建从事件循环，并放到容器
        subloops_[i]->setepolltimeoutcallback(std::bind(&TcpServer::epolltimeout,this,std::placeholders::_1));//设置超时回调
        subloops_[i]->settimercallback(std::bind(&TcpServer::removeconn,this,std::placeholders::_1));//设置闹钟回调
        threadpool_.addtask(std::bind(&EventLoop::run,subloops_[i].get()));
    }
}

TcpServer::~TcpServer()
{
    
}

void TcpServer::stop()
{
    //停止主从事件循环，
    mainloop_->stop();
    printf("主事件循环已停止\n");

    //停止从事件循环
    for(int i=0;i<threadnum_;i++)
    {
        subloops_[i]->stop();
    }
    printf("从事件循环已停止\n");
    //停止io线程
    threadpool_.stop();
    printf("io线程已停止\n");
}

void TcpServer::start()
{
    mainloop_->run();
}

void TcpServer::newconnection(std::unique_ptr<Socket> clientsock)
{
     //Connection* conn=new Connection(mainloop_,clientsock);
     spConnection conn(new Connection(subloops_[clientsock->fd()%threadnum_].get(),std::move(clientsock)));
     //spConnection conn=std::make_shared<Connection>(subloops_[clientsock->fd()%threadnum_],clientsock);
     conn->setclosecallback(std::bind(&TcpServer::closeconnection,this,std::placeholders::_1));
     conn->seterrorcallback(std::bind(&TcpServer::errorconnection,this,std::placeholders::_1));
     conn->setonmessagecallback(std::bind(&TcpServer::onmessage,this,std::placeholders::_1,std::placeholders::_2));
     conn->setsendcompletecallback(std::bind(&TcpServer::sendcomplete,this,std::placeholders::_1));
     //printf("new Connection(fd=%d,ip=%s,port=%d)",conn->fd(),conn->ip(),conn->port());
     {
        std::lock_guard<std::mutex> lock(mmutex_);
        conns_[conn->fd()]=conn;   //每连接一个放入map中，键值为clientsock的fd值；
     }
     
     subloops_[conn->fd()%threadnum_]->newConnection(conn);
     if(newconnectioncb_)newconnectioncb_(conn);    //回调EchoServer::HandleNewConnection
}
void TcpServer::closeconnection(spConnection conn)        //关闭客户端连接，在Connection中调用这个
{
    if(closeconnectioncb_)closeconnectioncb_(conn);   //回调EchoServer::HandleClose必须在删除connection前回调
    {
        std::lock_guard<std::mutex> lock(mmutex_);
        conns_.erase(conn->fd());
     }
    
    //delete conn;
}
void TcpServer::errorconnection(spConnection conn)        //关闭客户端连接，在Connection中调用这个
{
    if(errorconnectioncb_)errorconnectioncb_(conn);
    {
        std::lock_guard<std::mutex> lock(mmutex_);
        conns_.erase(conn->fd());
     }
    
    //delete conn;
}

void TcpServer::onmessage(spConnection conn,std::string& message) //处理消息请求
{
   if(onmessagecb_) onmessagecb_(conn,message);
}

void TcpServer::sendcomplete(spConnection conn)                    //数据发送完后，在connection中调用这个
{
    if(sendcompletecb_) sendcompletecb_(conn); //业务通过回调EchoServer中函数实现
}
void TcpServer::epolltimeout(EventLoop *loop)                     //epoll_wait()超时，调用这个回调函数   
{
    if(epolltimeoutcb_) epolltimeoutcb_(loop);
}

void TcpServer::setnewconnectioncb(std::function<void(spConnection)>fn)                   //处理连接请求
{
    newconnectioncb_=fn;
}
void TcpServer::setcloseconnectioncb(std::function<void(spConnection)>fn)        //关闭客户端连接，在Connection中调用这个
{
    closeconnectioncb_=fn;
}
void TcpServer::seterrorconnectioncb(std::function<void(spConnection)>fn)      //关闭客户端连接，在Connection中调用这个
{
    errorconnectioncb_=fn;
}
void TcpServer::setonmessagecb(std::function<void(spConnection,std::string&)>fn)   //处理客户端请求报文，在connection中回调这个函数
{
    onmessagecb_=fn;
}
void TcpServer::setsendcompletecb(std::function<void(spConnection)>fn)                    //数据发送完后，在connection中调用这个
{
    sendcompletecb_=fn;
}
void TcpServer::setepolltimeoutcb(std::function<void(EventLoop*)>fn)                    //epoll_wait()超时，调用这个回调函数
{
    epolltimeoutcb_=fn;
}
void TcpServer::removeconn(int fd)      //删除conns_中的Connection
{
    {
        std::lock_guard<std::mutex> lock(mmutex_);
        conns_.erase(fd);
     }
    if(removeconnectioncb_)removeconnectioncb_(fd);
}
void TcpServer::setremoveconnectioncb(std::function<void(int)> fn)
{
    removeconnectioncb_=fn;
}