#pragma once
#include "EventLoop.h"
#include "functional"
#include "Buffer.h"
#include <memory>
#include <atomic>
#include "TimeStamp.h"
class Connection;
using spConnection=std::shared_ptr<Connection>;
class Connection:public std::enable_shared_from_this<Connection>
{
private: 
    EventLoop* loop_;
    std::unique_ptr<Socket> connsock_;
    std::unique_ptr<Channel> connchannel_;
    Buffer inputBuf_;
    Buffer outputBuf_;

    std::function<void(spConnection)> closecallback_;
    std::function<void(spConnection)> errorcallback_;
    std::function<void(spConnection,std::string&&)> onmessagecallback_;
    std::function<void(spConnection)> writecompletecallback_;
    std::atomic_bool disconnect_;
    void sendinloop(std::string&& message);
    TimeStamp lasttime_;
public:
    Connection(EventLoop*loop,std::unique_ptr<Socket> sock);
    ~Connection();
    int fd();
    std::string ip();
    uint16_t port();
    void setclosecallback(std::function<void(spConnection)> );
    void seterrorcallback(std::function<void(spConnection)> );
    void setonmessagecallback(std::function<void(spConnection,std::string&&)>);
    void setwritecompletecallback(std::function<void(spConnection)> );
    
    void send(std::string&& message);
    TimeStamp getlasttime(){return lasttime_;}
    void shutdown(){::shutdown(fd(),SHUT_WR);}
    void remove(){disconnect_=true;connchannel_->remove();closecallback_(shared_from_this());}
};