#pragma once
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <functional>
#include <sys/socket.h>
#include <sys/types.h>          
#include <arpa/inet.h>
#include <sys/fcntl.h>
#include <sys/epoll.h>
#include <netinet/tcp.h>      // TCP_NODELAY需要包含这个头文件。
#include "InetAddress.h"
#include "Socket.h"
#include <memory>
#include "EventLoop.h"

//socket是封装socket，epoll封装epoll，channel是把这两个通过通道连起来，封装了socket添加到epoll，以及接收返回事件,并封装返回事件的处理操作；

class EventLoop;

class Channel
{
private:
    int fd_=-1;
    //Epoll* ep_=nullptr;
    EventLoop* loop_=nullptr;
    bool inepoll_=false;
    uint32_t events_=0;
    uint32_t revents_=0;
    std::function<void()> readcallback_;         // fd_读事件的回调函数，如果是acceptchannel，将回调Acceptor::newconnection()，如果是clientchannel，将回调Channel::onmessage()。
    std::function<void()> closecallback_;        // 关闭fd_的回调函数，将回调Connection::closecallback()。
    std::function<void()> errorcallback_;        // fd_发生了错误的回调函数，将回调Connection::errorcallback()。
    std::function<void()> writecallback_;        // fd_发生了错误的回调函数，将回调Connection::errorcallback()。
public:
    Channel(EventLoop* loop,int fd); //一个epoll对应多个channel
    ~Channel();
    int fd();               //channel对应唯一一个fd
    void useET();           //设置边缘触发
    void enablereading();   //监听读事件
    void disablereading();   //取消读事件
    void enablewriting();   //监听写事件
    void disablewriting();   //取消写事件
    void diableall();        //取消全部事件
    void remove();           //从红黑树删除

    void setinepoll();      //添加到epoll红黑树上
    void setrevents(uint32_t ev);   //设置返回事件数组
    bool inpool();                  //判断在不在树上
    uint32_t events();              //返回监管事件
    uint32_t revents();             //返回触发事件
    
    void handleevent();    //事件处理函数，处理epoll_wait返回的事件

    void setreadcallback(std::function<void()> fn);
    void setclosecallback(std::function<void()> fn);
    void seterrorcallback(std::function<void()> fn);
    void setwritecallback(std::function<void()> fn);

};