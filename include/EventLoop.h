#pragma once
#include "Epoll.h"
#include <functional>
#include <sys/syscall.h>
#include <memory>
#include <queue>
#include <atomic>
#include <sys/syscall.h>
#include <map>
#include "Connection.h"
#include <unistd.h>
#include <mutex>
#include <sys/eventfd.h>
#include <sys/timerfd.h>

class Channel;
class Epoll;
class Connection;
using spConnection=std::shared_ptr<Connection>;
//封装事件轮询的代码，同时包含epoll所有信息，可以代替epoll，相当于epoll的扩展了，装饰器模式

class EventLoop
{
private:
    std::unique_ptr<Epoll> ep_;  //每个事件循环只有一个epoll
    std::function<void(EventLoop*)> epolltimeoutcallback_;      //epoll_wait()超时回调
    pid_t threadid_;    //事件循环所在id
    std::queue<std::function<void()>> taskqueue_;               //任务队列
    std::mutex mutex_;
    int wakeupfd_;            //创建一个eventfd等待被唤醒   
    std::unique_ptr<Channel> wakechannel_;     
    int timerfd_;       //定时器fd
    std::unique_ptr<Channel> timerchannel_; 
    bool mainloop_;     //判断是否是主事件循环
    std::mutex mmutex_;                 //保护conns_
    std::map<int,spConnection> conns_;  //存放运行在该循环上的所有Connection对象
    std::function<void(int)> timercallback_;    //删除TcpServer中超时的Connection，被设置会TcpServer::removeconn()
    int timetvl_;                                //闹钟时间间隔
    int timeout_;                                //超时时间
    std::atomic_bool stop_;             //停止标志位,如果为true停止事件循环
public:
    EventLoop(bool mainloop_,int timetvl=30,int timeout=30);    //创建epoll对象ep
    ~EventLoop();   //销毁epoll对象ep
    void run();     //运行事件轮询
    void stop();    //停止事件循环

    void updatechannel(Channel* ch);  //把channel更新到红黑树上
    void setepolltimeoutcallback(std::function<void(EventLoop*)>fn);
    void removechannel(Channel* ch); //从红黑树删除channel
    bool isinloopthread();          //判断当前线程是否为事件循环线程
    void queueinloop(std::function<void()>fn);             //工作函数入队
    void wakeup();              //唤醒事件循环
    void handlewakeup();        //唤醒后执行的函数

    void handletimer();         //闹钟响时执行的函数
    void newConnection(spConnection conn);  //增加新的Connection
    void settimercallback(std::function<void(int)>fn);    //设置定时器回调函数,被设置会TcpServer::removeconn()
    
};
