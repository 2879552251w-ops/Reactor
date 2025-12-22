#include "Epoll.h"
#include "Channel.h"
/*
class Epoll
{
private:
    static const int MAX_EVENT=100;
    int epollfd_=-1;
    epoll_event evs[MAX_EVENT];
public:
    Epoll();
    ~Epoll();

    void addfd(int fd,uint32_t events);
    std::vector<epoll_event> loop(int timeout=-1);
};
*/

Epoll::Epoll()
{
    if((epollfd_=epoll_create(1))==-1)
    {
        perror("epoll creat");exit(-1);
    }
}
Epoll::~Epoll()
{
    ::close(epollfd_);
}

void Epoll::updateChannel(Channel* ch)
{
    epoll_event ev;
    ev.events=ch->events();
    ev.data.ptr=ch;
    if(ch->inpoll())
    {
        if(epoll_ctl(epollfd_,EPOLL_CTL_MOD,ch->fd(),&ev)==-1)
        {
            printf("MOD failed"); exit(-1);
        }
    }
    else
    {
        if(epoll_ctl(epollfd_,EPOLL_CTL_ADD,ch->fd(),&ev)==-1)
        {
            printf("add failed"); exit(-1);
        }
        ch->setinepoll();
    }
}

std::vector<Channel*> Epoll::loop(int timeout)
{
    std::vector<Channel*> ans;
    //bzero(evs_,sizeof(evs_));
    int infds=epoll_wait(epollfd_,evs_,MAX_EVENT,timeout);       // 等待监视的fd有事件发生。

    // 返回失败。
    if (infds < 0)
    {
        if(errno==EINTR) return {};
        else 
        {
            perror("epoll_wait() failed"); exit(-1);
        }
    }
    // 超时。
    if (infds == 0)
    {
         printf("epoll_wait() timeout.\n"); return{};
    }
    ans.reserve(infds);
    // 如果infds>0，表示有事件发生的fd的数量。
    for (int ii=0;ii<infds;ii++)       // 遍历epoll返回的数组evs。
    {
        Channel* ch=(Channel*)evs_[ii].data.ptr;
        ch->setrevents(evs_[ii].events);
        ans.push_back(ch);     
    }
    return ans;
}

void Epoll::removechannel(Channel* ch)
{
    if(ch->inpoll())
    {
        if(epoll_ctl(epollfd_,EPOLL_CTL_DEL,ch->fd(),0)==-1)
        {
            printf("MOD failed"); exit(-1);
        }
    }
}