#pragma once
#include "EventLoop.h"
#include "Channel.h"
#include "Acceptor.h"
#include "Connection.h"
#include "functional"
#include <map>
#include "ThreadPool.h"

const char* strerror_tl(int err);
class Acceptor;
class TcpServer
{
private:
    //using spConnection=std::shared_ptr<Connection>;
    EventLoop mainloop_;
    std::vector<std::unique_ptr<EventLoop>> subloops_;
    Acceptor acceptor_;
    ThreadPool tp_;
    int threadnum_; //从事件循环个数

    std::map<int,spConnection> conns_;
    std::function<void(spConnection)> closeconnectioncb_;
    std::function<void(spConnection)> errorconnectioncb_;
    std::function<void(spConnection)> sendcompletecb_;
    std::function<void(spConnection,std::string&&)> onmessagecb_;
    std::function<void(EventLoop*)> epolltimeoutcb_;
public:
    TcpServer(const std::string& ip,uint16_t port,int threadnum=sysconf(_SC_NPROCESSORS_ONLN));
    ~TcpServer();
    void start();
    void stop();
    void seterrorconnectioncb(std::function<void(spConnection)>fn) ;
    void setsendcompletecb(std::function<void(spConnection)>fn);
    void setcloseconnectioncb(std::function<void(spConnection)>fn);
    void setonmessagecb(std::function<void(spConnection,std::string&&)>fn);
    void setepolltimeoutcb(std::function<void(EventLoop*)>fn) ;
};