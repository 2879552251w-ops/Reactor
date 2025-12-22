#include "TimerQueue.h"
#include "EventLoop.h"

TimerQueue::TimerQueue(EventLoop* loop)
    : timerfd_(::timerfd_create(CLOCK_MONOTONIC, TFD_NONBLOCK | TFD_CLOEXEC)),
      timerch_(loop,timerfd_),
      isdoingcb_(false),loop_(loop)
{
    if (timerfd_ < 0) {
        perror("timerfd_create");
        abort();
    }
    timerch_.setreadcallback(std::bind(&TimerQueue::handleRead,this));
    timerch_.enablereading();
}
TimerQueue::~TimerQueue()
{
    ::close(timerfd_);
}
void TimerQueue::addTimer(Timer* timer) {
    loop_->runinloop(std::bind(&TimerQueue::insert,this,timer));
}

void TimerQueue::insert(Timer* timer) {
    bool earliestChanged = timers_.empty() || *timer < **timers_.begin(); //判断是不是最早
    timers_.insert(timer);

    if (earliestChanged) {
        // 更新时间最早的触发时间
        struct itimerspec newValue;
        memset(&newValue, 0, sizeof(newValue));
        int64_t microseconds = timer->getEndtime().toint() - TimeStamp().toint();
        if (microseconds < 100) microseconds = 100;
        newValue.it_value.tv_sec = microseconds / 1000000;
        newValue.it_value.tv_nsec = (microseconds % 1000000) * 1000;
        timerfd_settime(timerfd_, 0, &newValue, nullptr);
    }
}
void TimerQueue::handleRead() {
    uint64_t howmany;
    ssize_t n = ::read(timerfd_, &howmany, sizeof(howmany));
    if (n != sizeof(howmany)) {
        perror("read timerfd");
    }

    TimeStamp now;
    std::vector<Timer*> expired = getExpired(now);
    cancelqueue_.clear();
    isdoingcb_ = true;
    for (auto timer : expired)
        timer->exec();
    isdoingcb_ = false;

    reset(expired);
}

std::vector<Timer*> TimerQueue::getExpired(TimeStamp now) {
    std::vector<Timer*> result;
    Timer dummy([]{},now);
    auto end=timers_.lower_bound(&dummy); //第一个大于当前时间
    for (auto it = timers_.begin(); it != end; ++it)
        result.push_back(*it);
    timers_.erase(timers_.begin(), end);
    return result;
}
void TimerQueue::reset(const std::vector<Timer*>& expired) {
    //TimeStamp now;
    for (auto timer : expired) {
        if (timer->isevery()&&!cancelqueue_.count(timer)) {
            TimeStamp next(timer->getEndtime().toint() + timer->getretime()); // 例：每1s执行一次
            timer->setNext(next);
            insert(timer);
        } else {
            delete timer;  // 单次定时器销毁
        }
    }

    if (!timers_.empty()) {
        Timer* next = *timers_.begin();
        struct itimerspec newValue;
        memset(&newValue, 0, sizeof(newValue));
        int64_t microseconds = next->getEndtime().toint() - TimeStamp().toint();
        newValue.it_value.tv_sec = microseconds / 1000000;
        newValue.it_value.tv_nsec = (microseconds % 1000000) * 1000;
        timerfd_settime(timerfd_, 0, &newValue, nullptr);
    }
}

void TimerQueue::cancel(Timer* timer)
{
    loop_->runinloop(std::bind(&TimerQueue::cancelinloop,this,timer));
}

void TimerQueue::cancelinloop(Timer* timer)
{
    auto it = timers_.find(timer);
    if (it != timers_.end()) {
        bool earliest = (timer == *timers_.begin());
        timers_.erase(timer);
        delete timer;  // 立即销毁
        if (earliest && !timers_.empty()) {
            Timer* next = *timers_.begin();
            struct itimerspec newValue{};
            int64_t microseconds = next->getEndtime().toint() - TimeStamp().toint();
            newValue.it_value.tv_sec = microseconds / 1000000;
            newValue.it_value.tv_nsec = (microseconds % 1000000) * 1000;
            timerfd_settime(timerfd_, 0, &newValue, nullptr);
        }
    } else if (isdoingcb_) {
        cancelqueue_.insert(timer); // 延迟取消
    }
}
