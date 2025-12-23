#pragma once
#include "TcpServer.h"
#include <functional>
#include "ThreadPool.h"

class EchoServer
{
private:
    TcpServer tcpserver_;
    ThreadPool threadpool_;   //工作线程池
public:
    EchoServer(const std::string &ip,const uint16_t port,int subthreadnum=3,int workthreadnum=5);       //初始化tcpserver_
    ~EchoServer();

    void start();                           //运行事件循环
    void HandleNewConnection(spConnection cientsock);                   //处理连接请求
    void HandleClose(spConnection conn);        //关闭客户端连接，在Connection中调用这个
    void HandleError(spConnection conn);        //关闭客户端连接，在Connection中调用这个
    void HandleMessage(spConnection conn,std::string& message);   //处理客户端请求报文，在connection中回调这个函数
    void HandleSendComplete(spConnection conn);                    //数据发送完后，在connection中调用这个
    void HandleTimeOut(EventLoop *loop);                     //epoll_wait()超时，调用这个回调函数 

    void OnMessage(spConnection conn,std::string& message);  //处理客户端的请求报文，用于添加到线程池
    void stop();
};
