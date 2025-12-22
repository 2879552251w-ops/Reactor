#pragma once
#include "TcpServer.h"
#include "functional"
#include "ThreadPool.h"

class EchoServer
{
private:
    //using spConnection=std::shared_ptr<Connection>;
    TcpServer tcpserver_;
    ThreadPool wktp_;
public:
    EchoServer(const std::string& ip,const uint16_t port,int subthreadnum=sysconf(_SC_NPROCESSORS_ONLN),int wkthreadnum=3);
    ~EchoServer();
    void start();
    void stop();
};