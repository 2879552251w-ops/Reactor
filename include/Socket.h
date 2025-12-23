#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include "InetAddress.h"
#include <sys/fcntl.h>
#include <netinet/tcp.h>
//创建非阻塞fd
int createnonblockfd();
class Socket
{
private:
    const int fd_;       //每个socket都有一个fd，通过构造传进来
    std::string ip_;    //如果是服务端存放监听ip，如果是客户端存放对端ip
    uint16_t port_; 
public:
    Socket(int fd);     //传入一个fd 
    ~Socket();          //关闭fd

    std::string ip()const;
    uint16_t port()const; 
    int fd() const;     //返回fd
    void setreuseaddr(bool on);
    void setreuseport(bool on);
    void settcpnodelay(bool on);
    void setkeepactive(bool on);
    void bind(const InetAddress& servaddr);
    void listen(int nn=128);
    int accept(InetAddress& clientaddr);
    void setipport(const std::string& ip,uint16_t port);
};