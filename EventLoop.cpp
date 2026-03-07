#include "EventLoop.h"

#include "signal.h"
#include "Current_Thread.h"
#include "Connection.h"


namespace {
class IgnoreSigPipe
{
public:
    IgnoreSigPipe()
    {
        ::signal(SIGPIPE, SIG_IGN);
    }
};

IgnoreSigPipe initObj;   // 自动静态初始化，只执行一次
}

int creatEventFd()
{
    int fd=eventfd(0,EFD_NONBLOCK);
    if(fd<0) 
    {
        printf("evenfd 创建失败\n");
        exit(-1);
    }
    return fd;
}

EventLoop::EventLoop(bool ismainloop)
    :weakupfd_(creatEventFd()),
    evch_(this,weakupfd_),
    inpending_(false),
    timerqueue_(this),
    ismainloop_(ismainloop),stop_(false)
{
    evch_.setreadcallback([this]
    {
        uint64_t buf;
        ::read(weakupfd_,&buf,sizeof(buf));
    });
    evch_.enablereading();
}
EventLoop::~EventLoop()
{
    ::close(weakupfd_);
}

void EventLoop::loop()
{
    if(!ismainloop())
    runevery(8000000,[this]
    {
        for(auto it=conns_.begin();it!=conns_.end();)
        {
            auto sp=(*it).second.lock();
            if(sp)
            {
                TimeStamp now;
                if(now.toint()-sp->getlasttime().toint()>=8000000)
                {
                    it=conns_.erase(it);
                    sp->remove();
                }
                else ++it;
            }
            else
            {
                it=conns_.erase(it);
            }
        }
    }
    ,8000000);
    loopthread_=current_thread::getcurid();
    printf("this loop in thread:%d\n",current_thread::getcurid());
    std::vector<Channel*> chs;
    while (!stop_)        // 事件循环。
    {
        chs=ep_.loop();
        if(chs.empty())
        {
            if(epolltimeoutcallback_) epolltimeoutcallback_(this);
        }
        // 如果infds>0，表示有事件发生的fd的数量。
        for (auto&ch:chs)       // 遍历epoll返回的数组evs。
        {
            ch->handleevent();
        }
        dopendingFunctors(); //在这里do，减少唤醒次数
    }
}

void EventLoop::setepolltimeoutcallback(std::function<void(EventLoop*)>fn)
{
     epolltimeoutcallback_=fn;
}
void EventLoop::updatechannel(Channel* ch)
{
    ep_.updateChannel(ch);
}
void EventLoop::removechannel(Channel* ch)
{
    ep_.removechannel(ch);
}
void EventLoop::weakup()
{
    //printf("确实weakup了\n");
    uint64_t buf=1;
    ::write(weakupfd_,&buf,sizeof(buf));
}
bool EventLoop::isinloop()
{
    return loopthread_==current_thread::getcurid();
}
void EventLoop::queueinloop(std::function<void()> fn)
{
    {
        std::lock_guard<std::mutex> lock(mutex_);
        pendingfunctors_.emplace_back(std::move(fn));
    }
    if(!isinloop()||inpending_)
    {
        weakup();
    }
}
void EventLoop::runinloop(std::function<void()>fn)
{
    if(isinloop()) fn();
    else
    queueinloop(std::move(fn));
}

void EventLoop::dopendingFunctors()
{
    //printf("dopending\n");
    //if(pendingfunctors_.empty())
    std::vector<std::function<void()>> funcs;
    inpending_=true;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        funcs.swap(pendingfunctors_);
    }
    for(auto& f:funcs)
    {
        //printf("发送回去超级女声\n");
        f();
    }
    inpending_=false;
}

void EventLoop::runat(TimeStamp time,std::function<void()>cb)
{
    Timer* timer=new Timer(cb,time);
    timerqueue_.addTimer(timer);
}
void EventLoop::runafter(int64_t delay_us, std::function<void()> cb)
{
    TimeStamp when(TimeStamp().toint() + delay_us);
    Timer* timer = new Timer(cb, when);
    timerqueue_.addTimer(timer);
}
void EventLoop::runevery(int64_t first_delay_us, std::function<void()> cb, uint32_t interval_us)
{
    TimeStamp first(TimeStamp().toint() + first_delay_us);
    Timer* timer = new Timer(cb, first, true, interval_us);
    timerqueue_.addTimer(timer);
}
void EventLoop::addconn(std::weak_ptr<Connection> conn)
{
    auto sp=conn.lock();
    if(sp)
    conns_[sp->fd()]=conn;
}
void EventLoop::stop()
{
    runinloop([this]{
    stop_=true;
    weakup();
    });
}