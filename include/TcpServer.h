#pragma once

#include "InetAddress.h"
#include "Socket.h"
#include "Channel.h"
#include "EventLoop.h"
#include <functional>
#include "Acceptor.h"
#include "Connection.h"
#include <map>
#include "ThreadPool.h"
#include <memory>

//网络服务类
class TcpServer
{
private:
    std::unique_ptr<EventLoop> mainloop_;  //一个TcpServer可以有多个事件循环，单线程目前只用一个
    std::vector<std::unique_ptr<EventLoop>> subloops_; //从事件循环的数组
    Acceptor acceptor_;
    int threadnum_;       //线程池大小，也就是从事件的个数
    ThreadPool threadpool_; //增加线程池 

    std::mutex mmutex_;                  //保护conns_
    std::map<int,spConnection> conns_;  //存放Connection

    std::function<void(spConnection)> newconnectioncb_;
    std::function<void(spConnection)> closeconnectioncb_;
    std::function<void(spConnection)> errorconnectioncb_;
    std::function<void(spConnection,std::string&)> onmessagecb_;
    std::function<void(spConnection)> sendcompletecb_;
    std::function<void(EventLoop *)> epolltimeoutcb_;
    std::function<void(int)>         removeconnectioncb_;//回调上层业务类HandleRemove；
public:
    TcpServer(const std::string &ip,const uint16_t port,int threadnum=3); //构造函数需要把服务端ip地址以及端口号传进来
    ~TcpServer();
    void start();                           //运行事件循环
    void newconnection(std::unique_ptr<Socket> clientsock);                   //处理连接请求
    void closeconnection(spConnection conn);        //关闭客户端连接，在Connection中调用这个
    void errorconnection(spConnection conn);        //关闭客户端连接，在Connection中调用这个
    void onmessage(spConnection conn,std::string& message);   //处理客户端请求报文，在connection中回调这个函数
    void sendcomplete(spConnection conn);                    //数据发送完后，在connection中调用这个
    void epolltimeout(EventLoop *loop);                     //epoll_wait()超时，调用这个回调函数  
        
    void setnewconnectioncb(std::function<void(spConnection)>);                   //处理连接请求
    void setcloseconnectioncb(std::function<void(spConnection)>);        //关闭客户端连接，在Connection中调用这个
    void seterrorconnectioncb(std::function<void(spConnection)>);        //关闭客户端连接，在Connection中调用这个
    void setonmessagecb(std::function<void(spConnection,std::string&)>);   //处理客户端请求报文，在connection中回调这个函数
    void setsendcompletecb(std::function<void(spConnection)>);                    //数据发送完后，在connection中调用这个
    void setepolltimeoutcb(std::function<void(EventLoop*)>);                     //epoll_wait()超时，调用这个回调函数
    void setremoveconnectioncb(std::function<void(int)>);                            //设置removeconnectioncb_

    void removeconn(int fd);    //删除conns中的Connection对象，在EventLoop::handletimer()中将回调这个函数
    void stop(); //停止loop线程

};