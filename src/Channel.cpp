#include "Channel.h"

/*
class Channel {
public:
    Channel(EventLoop* loop,int fd);
    ~Channel();
    int fd();
    void useET();
    void enablereading();
    void setinepoll();
    void setrevents();
    bool inpool();
};
*/

Channel::Channel(EventLoop*loop,int fd):loop_(loop),fd_(fd)
{

}

Channel::~Channel()
{

}

int Channel::fd()
{
    return fd_;
}


void Channel::useET()
{
    events_|=EPOLLET;
}
void Channel::enablereading()
{
    events_|=EPOLLIN;
    loop_->updatechannel(this);
}
void Channel::disablereading()   //取消读事件
{
    events_&=~EPOLLIN;
    loop_->updatechannel(this);
}
void Channel::enablewriting()   //监听写事件
{
    events_|=EPOLLOUT;
    loop_->updatechannel(this);
}
void Channel::disablewriting()   //取消写事件
{
    events_&=~EPOLLOUT;
    loop_->updatechannel(this);
}

void Channel::diableall()        //取消全部事件
{
    events_=0;
    loop_->updatechannel(this);
}
void Channel::remove()           //从红黑树删除
{
    diableall();                 //先取消全部事件
    loop_->removechannel(this);  //从红黑树删除
}
void Channel::setinepoll()
{
    inepoll_=true;
}
void Channel::setrevents(uint32_t ev)
{
    revents_=ev;
}
bool Channel::inpool()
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
    if (revents_ & EPOLLRDHUP)                     // 对方已关闭，有些系统检测不到，可以使用EPOLLIN，recv()返回0。
    {
        closecallback_();
    }                                //  普通数据  带外数据
    else if (revents_ & (EPOLLIN|EPOLLPRI))   // 接收缓冲区中有数据可以读，回调读事件函数，包括监听与客户socket
    {
       readcallback_();
    }
    else if (revents_ & EPOLLOUT)                  // 有数据需要写，暂时没有代码，以后再说。
    {
        writecallback_();
    }
    else                       // 其它事件，都视为错误,回调删除connection对象的函数
    {
        errorcallback_();
    }
}

//设置读回调
void Channel::setreadcallback(std::function<void()> fn)
{
    readcallback_=fn;
}
//设置客户端关闭回调
void Channel::setclosecallback(std::function<void()> fn)
{
    closecallback_=fn;
}
//设置客户端错误回调
void Channel::seterrorcallback(std::function<void()> fn)
{
    errorcallback_=fn;
}
//设置写事件回调
void Channel::setwritecallback(std::function<void()> fn)
{
    writecallback_=fn;
}
