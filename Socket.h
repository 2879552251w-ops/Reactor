#pragma once 
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/types.h>          
#include <arpa/inet.h>
#include <sys/fcntl.h>
#include <sys/epoll.h>
#include <netinet/tcp.h>      // TCP_NODELAY需要包含这个头文件
#include "InetAddress.h"

int createnonblocking();
class Socket
{
private:
    const int fd_;
    std::string ip_;
    uint16_t port_;
public:
    Socket(int fd);
    ~Socket();

    uint16_t port();
    std::string ip();
    int fd() const;
    void setaddr(const InetAddress &clientaddr);

    void setreuseaddr();
    void setreuseport();
    void setnodelay();
    void setalive();
    void bind(const InetAddress& servaddr);
    void listen(int n=128);
    int accept(InetAddress &clientaddr);
};