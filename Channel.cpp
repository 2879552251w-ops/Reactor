#include "Channel.h"
#include "EventLoop.h"
#include "Connection.h"
/*
class Channel
{
private:
    Epoll* ep_=nullptr;
    int fd_=-1;
    bool inepoll_=false;
    uint32_t events_=0;
    uint32_t revent_=0;
public:
    Channel(Epoll* ep,int fd);
    ~Channel();

    int fd();
    void useet();
    void enablereading();
    void setinepoll();
    void setrevents(uint32_t ev);
    void inpoll();
    uint32_t events();
    uint32_t revents();
};
*/

Channel::Channel(EventLoop* loop,int fd):loop_(loop),fd_(fd)
{

}

Channel::~Channel()
{
}

int Channel::fd()
{
    return fd_;
}
void Channel::useet()
{
    events_|=EPOLLET;
}
void Channel::enablereading()
{
    events_|=EPOLLIN;
    loop_->updatechannel(this);
}
void Channel::enablewriting()
{
    events_|=EPOLLOUT;
    loop_->updatechannel(this);
}
void Channel::disablereading()
{
    events_&=~EPOLLIN;
    loop_->updatechannel(this);
}
void Channel::disablewriting()
{
    events_&=~EPOLLOUT;
    loop_->updatechannel(this);
}
bool Channel::iswriting()
{
    return events_&EPOLLOUT;
}
void Channel::disableAll()
{
    events_=0;
    loop_->updatechannel(this);
}
void Channel::remove()
{
    disableAll();
    loop_->removechannel(this);
}
void Channel::setinepoll()
{
    inepoll_=true;
}
void Channel::setrevents(uint32_t ev)
{
    revents_=ev;
}
bool Channel::inpoll()
{
    return inepoll_;
}
uint32_t Channel::events()
{
    return events_;
}
uint32_t Channel::revents()
{
    return revents_;
}
void Channel::handleevent()
{
    if (revents_ & EPOLLHUP && !(revents_ & EPOLLIN)) 
    {
        //remove();
        if (closecallback_) closecallback_();
    }

    if (revents_ & EPOLLERR) 
    {
        //remove();
        if (errorcallback_) errorcallback_();
    }

    if (revents_ & (EPOLLIN | EPOLLPRI | EPOLLRDHUP)) 
    {
        if (readcallback_) readcallback_(); //readcallback(readtime)
    }

    if (revents_ & EPOLLOUT) 
    {
        if (writecallback_) writecallback_();
    }

        
}

void Channel::setreadcallback(std::function<void()> fn)
{
    readcallback_=fn;
}

void Channel::setclosecallback(std::function<void()>fn)
{
    closecallback_=fn;
}
void Channel::seterrorcallback(std::function<void()>fn)
{
    errorcallback_=fn;
}
void Channel::setwritecallback(std::function<void()>fn)
{
    writecallback_=fn;
}
