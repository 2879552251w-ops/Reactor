#pragma once
#include "Epoll.h"
#include <functional>

class EventLoop;
class Channel
{
private:
    //Epoll* ep_=nullptr;
    EventLoop* loop_;
    int fd_=-1;
    bool inepoll_=false;
    uint32_t events_=0;
    uint32_t revents_=0;
    //bool islisten_=false;
    std::function<void()> readcallback_;
    std::function<void()> closecallback_;
    std::function<void()> errorcallback_;
    std::function<void()> writecallback_;

    std::weak_ptr<void> tie_;
public:
    Channel(EventLoop* loop,int fd);
    ~Channel();

    int fd();
    void useet();
    void enablereading();
    void enablewriting();
    void disablereading();
    void disablewriting();
    void disableAll();
    void remove();
    bool iswriting();
    void setinepoll();
    void setrevents(uint32_t ev);
    bool inpoll();
    uint32_t events();
    uint32_t revents();
    void handleevent();
    void onmessage();
    void newconnection(Socket* servsok);
    void setreadcallback(std::function<void()> fn);
    void setclosecallback(std::function<void()>);
    void seterrorcallback(std::function<void()>);
    void setwritecallback(std::function<void()>);

    void tie(const std::shared_ptr<void>& sp) {tie_=sp;}
};