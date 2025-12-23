#include "EchoServer.h"
/*
class EchoServer
{
private:
    TcpServer tcpserver_;
public:
    EchoServer(const std::string &ip,const uint16_t port);       //初始化tcpserver_
    ~EchoServer();

    void start();                           //运行事件循环
    void HandleNewConnection(Socket* clientsock);                   //处理连接请求
    void HandleClose(Connection* conn);        //关闭客户端连接，在Connection中调用这个
    void HandleError(Connection* conn);        //关闭客户端连接，在Connection中调用这个
    void HandleMessage(Connection* conn,std::string message);   //处理客户端请求报文，在connection中回调这个函数
    void HandleSendComplete(Connection* conn);                    //数据发送完后，在connection中调用这个
    void HandleTimeOut(EventLoop *loop);                     //epoll_wait()超时，调用这个回调函数 
};
*/

EchoServer::EchoServer(const std::string &ip,const uint16_t port,int subthreadnum,int workthreadnum)
            :tcpserver_(ip,port,subthreadnum),threadpool_(workthreadnum,"WORKS")       //初始化tcpserver_
{


    //以下代码不是必须的，业务关心什么事件就设置对应的回调函数
    tcpserver_.setnewconnectioncb(std::bind(&EchoServer::HandleNewConnection,this,std::placeholders::_1));
    tcpserver_.setcloseconnectioncb(std::bind(&EchoServer::HandleClose,this,std::placeholders::_1));
    tcpserver_.seterrorconnectioncb(std::bind(&EchoServer::HandleError,this,std::placeholders::_1));
    tcpserver_.setonmessagecb(std::bind(&EchoServer::HandleMessage,this,std::placeholders::_1,std::placeholders::_2));
    tcpserver_.setsendcompletecb(std::bind(&EchoServer::HandleSendComplete,this,std::placeholders::_1));
    //tcpserver_.setremoveconnectioncb([]{});
    //tcpserver_.setepolltimeoutcb(std::bind(&EchoServer::HandleTimeOut,this,std::placeholders::_1));
}
EchoServer::~EchoServer()
{

}

void EchoServer::stop()
{
    //停止工作线程
    threadpool_.stop();
    printf("工作线程已停止\n");

    //停止io线程以及主从事件循环
    tcpserver_.stop();
}

void EchoServer::start()                           //运行事件循环
{
    tcpserver_.start();    
}
void EchoServer::HandleNewConnection(spConnection conn)        //处理连接请求
{
    //printf("EchoServer::HandleNewConnection thread is %d:\n",syscall(SYS_gettid)); 
    //std::cout<<"New Connection Come In"<<std::endl;

    printf("%s:new Connection(fd=%d,ip=%s,port=%d)\n",Timestamp::now().tostring().c_str(),conn->fd(),conn->ip().data(),conn->port());
    //根据业务需求，可以增加其他代码
}
void EchoServer::HandleClose(spConnection conn)        //关闭客户端连接，在Connection中调用这个
{
    //std::cout<<"EchoServer connfd: "<<conn->fd()<<" close"<<std::endl;
    //std::cout<<"EchoServer connfd close"<<std::endl;
  
    printf("%s:Connection closed(fd=%d,ip=%s,port=%d)\n",Timestamp::now().tostring().c_str(),conn->fd(),conn->ip().data(),conn->port());
    //根据业务需求，可以增加其他代码
}
void EchoServer::HandleError(spConnection conn)        //关闭客户端连接，在Connection中调用这个
{
    //std::cout<<"EchoServer  error"<<std::endl;

    //根据业务需求，可以增加其他代码
}
void EchoServer::HandleMessage(spConnection conn,std::string& message)   //处理客户端请求报文，在connection中回调这个函数
{
   //printf("EchoServer::HandleMessage thread is %d:\n",syscall(SYS_gettid)); 

    if(threadpool_.size()==0)
    {
        //如果没有工作线程，直接在io线程调用
        OnMessage(conn,message);
    }
    else
    {
        //如果有工作线程，把业务添加到线程池的任务队列中
        threadpool_.addtask(std::bind(&EchoServer::OnMessage,this,conn,message));        
    }

}
void EchoServer::OnMessage(spConnection conn,std::string& message)   //处理客户端请求报文，添加到线程池中
{ 
    //printf("%s:Message (eventfd=%d):%s\n",Timestamp::now().tostring().c_str(),conn->fd(),message.c_str());
    message="reply:"+message;
    conn->send(message.data(),message.size());
}

void EchoServer::HandleSendComplete(spConnection conn)                    //数据发送完后，在connection中调用这个
{
    //std::cout<<"EchoServer send complete"<<std::endl;

    //根据业务需求，可以增加其他代码
}
void EchoServer::HandleTimeOut(EventLoop *loop)                     //epoll_wait()超时，调用这个回调函数 
{
    //std::cout<<"EchoServer timeout"<<std::endl;

    //根据业务需求，可以增加其他代码
}
