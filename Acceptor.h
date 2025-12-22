#pragma once
#include "EventLoop.h"
#include "functional"
#include <memory>
#include "Channel.h"
class Acceptor
{
private:
    EventLoop* loop_;
    Socket servsock_;
    Channel acceptchannel_;
    std::function<void(std::unique_ptr<Socket>)> newconnection_;
public:
    Acceptor(EventLoop*loop,const std::string& ip,int port);
    ~Acceptor();
    void setnewconnection(std::function<void(std::unique_ptr<Socket>)>fn);
};