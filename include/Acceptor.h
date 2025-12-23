#pragma once

#include "InetAddress.h"
#include "Socket.h"
#include "Channel.h"
#include "EventLoop.h"
#include <functional>
#include <memory>

class Acceptor
{
private:
    EventLoop* loop_; //Acceptor的事件循环通过构造传入,不析构
    Socket servsock_; //服务端用于监听的socket，构造中创建
    Channel acceptchannel_; //Acceptor对应的channel，构造中创建
    std::function<void(std::unique_ptr<Socket>)> newconnectioncb_; //处理客户端连接请求的回调函数
public:
    Acceptor(EventLoop* loop,const std::string& ip,uint16_t port);
    ~Acceptor();
    void newconnection();                   //处理连接请求
    void setnewconnectioncb(std::function<void(std::unique_ptr<Socket>)> fn);

};