#include "Acceptor.h"

Acceptor::Acceptor(EventLoop*loop,const std::string& ip,uint16_t port)
        :loop_(loop)
        ,servsock_(createnonblockfd())
        ,acceptchannel_(loop_,servsock_.fd())
{
    //servsock_=new Socket(createnonblockfd());
    InetAddress servaddr(ip,port);
    servsock_.setkeepactive(true);
    servsock_.setreuseaddr(true);
    servsock_.setreuseport(true);
    servsock_.settcpnodelay(true);
    servsock_.bind(servaddr);
    servsock_.listen(); 

    //acceptchannel_->setreadcallback(std::bind(&Channel::newconnection,acceptchannel_,servsock_));
    acceptchannel_.setreadcallback(std::bind(&Acceptor::newconnection,this));
    acceptchannel_.enablereading();
}

Acceptor::~Acceptor()
{
    //delete servsock_;
    //delete acceptchannel_;
}

#include "Connection.h"
void Acceptor::newconnection()                   //处理连接请求
{
    InetAddress clientaddr;             // 客户端的地址和协议。
    std::unique_ptr<Socket> clientsock(new Socket(servsock_.accept(clientaddr)));
    //printf ("accept client(fd=%d,ip=%s,port=%d) ok.\n",clientsock->fd(),clientaddr.ip(),clientaddr.port());
    clientsock->setipport(clientaddr.ip(),clientaddr.port());
    newconnectioncb_(std::move(clientsock));
}

void Acceptor::setnewconnectioncb(std::function<void(std::unique_ptr<Socket>)>fn)   //处理客户连接请求的回调函数
{
    newconnectioncb_=fn;
}