#pragma once
#include "Epoll.h"
#include "functional"
#include "sys/eventfd.h"
#include <mutex>
#include "Channel.h"
#include <memory>
#include "TimerQueue.h"
#include <unordered_map>
class Connection;

class EventLoop
{
private:
    Epoll ep_;
    bool ismainloop_;
    int weakupfd_;
    Channel evch_;
    std::mutex mutex_;
    std::function<void(EventLoop*)> epolltimeoutcallback_;
    std::vector<std::function<void()>> pendingfunctors_;
    bool inpending_;
    int loopthread_;
    void dopendingFunctors();
    void readhandle();
    TimerQueue timerqueue_;
    std::unordered_map<int,std::weak_ptr<Connection>> conns_;
    bool stop_;
public:
    EventLoop(bool);
    ~EventLoop();
    bool ismainloop(){return ismainloop_;}
    void loop();
    void stop();
    void updatechannel(Channel* ch);
    void setepolltimeoutcallback(std::function<void(EventLoop*)>) ;
    void removechannel(Channel *ch);
    void weakup();
    void queueinloop(std::function<void()>);
    bool isinloop();
    void runinloop(std::function<void()>);
    void runat(TimeStamp time,std::function<void()>cb);
    void runafter(int64_t delay_us,std::function<void()>cb);
    void runevery(int64_t first_delay_us,std::function<void()>cb,uint32_t timeinterval_ns);
    void addconn(std::weak_ptr<Connection> conn);
};