#pragma once

#include "InetAddress.h"
#include "Socket.h"
#include "Channel.h"
#include "EventLoop.h"
#include <functional>
#include "Buffer.h"
#include "Timestamp.h"
#include <memory>
#include <atomic>

class EventLoop;
class Channel;
class Connection;
using spConnection=std::shared_ptr<Connection>;

class Connection:public std::enable_shared_from_this<Connection>
{
private:
    EventLoop* loop_; //Connection的事件循环通过构造传入,不析构
    std::unique_ptr<Socket> clientsock_; //服务端用于监听的socket，构造中创建
    std::unique_ptr<Channel> clientchannel_; //Connection对应的channel，构造中创建
    std::function<void(spConnection)> closecallback_;  //关闭连接的回调函数，将回调tcpserver的tcpserver::closeconnection
    std::function<void(spConnection)> errorcallback_;  //处理错误的回调函数，将回调tcpserver的tcpserver::closeconnection 
    std::function<void(spConnection,std::string&)> onmessagecallback_;  //处理报文的回调函数，将回调tcpserver的tcpserver::onmessage 
    std::function<void(spConnection)> sendcompletecallback_;  //发送完毕的回调
    std::atomic_bool disconnect_;               //客户端连接是否已断开，如果已断开，设置为true

    Buffer inputbuffer_;             //接收缓冲区
    Buffer outputbuffer_;            //发送缓冲区
    Timestamp lastatime_;            //时间戳，创建Connection对象时就是当前时间，每接收到一个报文，把时间戳更新为当前时间
public:
    Connection(EventLoop* loop,std::unique_ptr<Socket> clientsock);
    ~Connection();
    std::string ip()const;
    uint16_t port()const; 
    int fd() const;     //返回fd

    void closecallback();   //处理关闭的回调函数
    void errorcallback();   //处理错误的回调函数
    void onmessage();       //处理对端发送过来的消息
    void writecallback();   //处理写事件的回调函数，供channel回调

    void setclosecallback(std::function<void(spConnection)>fn);  //设置关闭fd_的回调函数
    void seterrorcallback(std::function<void(spConnection)>fn);  //设置处理错误的回调函数  
    void setonmessagecallback(std::function<void(spConnection,std::string&)>fn);  //设置处理报文的回调函数  
    void setsendcompletecallback(std::function<void(spConnection)>);  //设置发送完毕回调函数

    void send(const char* data,size_t size);        //无论io还是工作线程都调用这个函数
    //void sendinloop(const char* data,size_t size);  //如果是io线程，直接调用这个函数，如果是工作线程，把这个函数给io线程的工作队列
    void sendinloop(std::shared_ptr<std::string> data);  //如果是io线程，直接调用这个函数，如果是工作线程，把这个函数给io线程的工作队列
    bool timeout(time_t now,int val);   //判断TCP是否超时
};