#pragma once
#include <cstdio>       // perror, printf
#include <cstdlib>      // exit, atoi
#include <cstring>      // strlen, memset
#include <cerrno>       // errno
#include <unistd.h>     // close, read, write
#include <sys/types.h>
#include <sys/socket.h> // socket, bind, listen, accept, recv, send
#include <arpa/inet.h>  // inet_ntoa, htons, htonl
#include <netinet/in.h> // sockaddr_in
#include <fcntl.h>      // fcntl
#include <sys/epoll.h>  // epoll
#include <netinet/tcp.h>
#include <vector>
#include "InetAddress.h"
#include "Channel.h"

class Channel;

class Epoll
{
private:
    static const int MaxEvents=100;
    int epollfd_=-1;
    epoll_event events_[MaxEvents];
public:
    Epoll(); //创建epoll
    ~Epoll();
    //void addfd(int fd,uint32_t op); //添加fd到epoll
    void updatechannel(Channel* ch);
    void removechannel(Channel* ch);       //删除channel
    std::vector<Channel*> loop(int timeout=-1); //返回事件数组
};