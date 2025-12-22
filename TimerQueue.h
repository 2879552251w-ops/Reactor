#pragma once
#include <sys/timerfd.h>
#include <functional>
#include <vector>
#include <set>
#include <unistd.h>
#include <cstring>
#include "TimeStamp.h"
#include "Channel.h"

class EventLoop;
class Timer {
public:
    Timer(std::function<void()> cb, TimeStamp endtime, bool isevery = false,uint32_t retimeus=0)
        : cb_(std::move(cb)), endtime_(endtime), isevery_(isevery),retime_(retimeus) {}

    bool isevery() const { return isevery_; }
    void exec() { cb_(); }
    bool operator<(const Timer& other) const {
        return endtime_.toint() < other.endtime_.toint();
    }
    TimeStamp getEndtime() const { return endtime_; }
    void setNext(TimeStamp next) { endtime_ = next; }
    uint32_t getretime(){return retime_;}
private:
    std::function<void()> cb_;
    TimeStamp endtime_;
    bool isevery_;
    uint32_t retime_;
};

class TimerQueue {
public:
    TimerQueue(EventLoop* loop);
    ~TimerQueue();

    void addTimer(Timer* timer);
    void cancel(Timer* timer);

private:
    // 内部操作
struct TimerCmp {
    bool operator()(const Timer* a, const Timer* b) const {
        return a->getEndtime().toint() < b->getEndtime().toint();
    }
};    
    EventLoop* loop_;
    void handleRead();
    void reset(const std::vector<Timer*>& expired);
    std::vector<Timer*> getExpired(TimeStamp now);
    void insert(Timer* timer);
    void cancelinloop(Timer* time);

    int timerfd_;
    Channel timerch_;
    std::set<Timer*,TimerCmp> timers_;
    std::set<Timer*> cancelqueue_;
    bool isdoingcb_;
};


