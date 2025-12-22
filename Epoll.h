#pragma once
#include "Socket.h"
#include <vector>
class Channel;
class Epoll
{
private:
    static const int MAX_EVENT=100;
    int epollfd_=-1;
    epoll_event evs_[MAX_EVENT];
public:
    Epoll();
    ~Epoll();

    //void addfd(int fd,uint32_t events);
    void updateChannel(Channel* ch);
    std::vector<Channel*> loop(int timeout=-1);
    void removechannel(Channel* ch);
};