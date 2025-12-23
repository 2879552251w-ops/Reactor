#pragma once
#include <thread>
#include <iostream>
#include <atomic>
#include <mutex>
#include <functional>
#include <condition_variable>
#include <unistd.h>
#include <vector>
#include <queue>
#include <sys/types.h>
#include <sys/syscall.h>

class ThreadPool
{
private:
    std::vector<std::thread> threads_; //线程池中的任务
    std::queue<std::function<void()>> taskqueue_; //任务队列
    std::mutex mutex_;                  //保证取任务线程安全
    std::condition_variable condition_;     //任务队列同步的条件变量
    std::atomic_bool stop_;                 //线程池停止标志，在析构函数中设置为true，全部线程退出
    std::string threadtype_;                //工作线程还是io线程
public:
    ThreadPool(size_t threadnum,const std::string& type);
    ~ThreadPool();
    void addtask(std::function<void()> task);
    size_t size();              //获取线程池大小
    void stop();                //停止线程池
};