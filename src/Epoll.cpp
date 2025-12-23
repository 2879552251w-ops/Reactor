#include "Epoll.h"

/*
class Epoll
{
private:
    static const int MaxEvents=100;
    int epollfd_=-1;
    epoll_event events_[MaxEvents];
public:
    Epoll(); //创建epoll
    ~Epoll();
    void addfd(int fd,uint32_t op); //添加fd到epoll
    std::vector<epoll_event> loop(int timeout=-1); //返回事件数组
*/

Epoll::Epoll()
{
    if((epollfd_=epoll_create(1))==-1)
    {
        printf("file:%sfunction:%sline:%d error:%d",__FILE__,__FUNCTION__,__LINE__,errno);exit(-1);
    }
}

Epoll::~Epoll()
{
    close(epollfd_);
}
void Epoll::updatechannel(Channel* ch)
{
    epoll_event ev;
    ev.data.ptr=ch;
    ev.events=ch->events();
    if(ch->inpool())
    {
        if(epoll_ctl(epollfd_,EPOLL_CTL_MOD,ch->fd(),&ev)==-1)
        {
            printf("file:%sfunction:%sline:%d error:%d",__FILE__,__FUNCTION__,__LINE__,errno);exit(-1);
        }
    }
    else
    {
        if(epoll_ctl(epollfd_,EPOLL_CTL_ADD,ch->fd(),&ev)==-1)
        {
            printf("file:%sfunction:%sline:%d error:%d",__FILE__,__FUNCTION__,__LINE__,errno);exit(-1);
        }
        ch->setinepoll();       //别忘加到树上
    }
}

std::vector<Channel*> Epoll::loop(int timeout) //返回事件数组
{
    std::vector<Channel*> channels;      // 存放epoll_wait()返回事件的数组。

    bzero(events_,sizeof(events_));
        int infds=epoll_wait(epollfd_,events_,MaxEvents,timeout);       // 等待监视的fd有事件发生。

        // 返回失败。
        if (infds < 0)
        {
            // EBADF ：epfd不是一个有效的描述符。
            // EFAULT ：参数events指向的内存区域不可写。
            // EINVAL ：epfd不是一个epoll文件描述符，或者参数maxevents小于等于0。
            // EINTR ：阻塞过程中被信号中断，epoll_pwait()可以避免，或者错误处理中，解析error后重新调用epoll_wait()。
            // 在Reactor模型中，不建议使用信号，因为信号处理起来很麻烦，没有必要。------ 陈硕
            perror("epoll_wait() failed"); exit(-1);
        }

        // 超时。
        if (infds == 0)
        {
            //如果epoll超时，表示系统很空闲，返回channels将为空
            //printf("epoll_wait() timeout.\n"); 
            return channels;
        }
        for(int i=0;i<infds;i++)
        {
            Channel* ch=(Channel*)events_[i].data.ptr;
            ch->setrevents(events_[i].events);
            channels.push_back(ch);
        }
        return channels;
}

void Epoll::removechannel(Channel *ch)
{
    if(ch->inpool())
    {

        if(epoll_ctl(epollfd_,EPOLL_CTL_DEL,ch->fd(),0)==-1)
        {
            printf("file:%sfunction:%sline:%d error:%d",__FILE__,__FUNCTION__,__LINE__,errno);exit(-1);
        }
    }
}

