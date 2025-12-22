#pragma once
#include <mutex>
#include <queue>
#include <vector>
#include <condition_variable>
#include <functional>
#include <thread>
#include <atomic>
#include <unistd.h>
#include <string>

class ThreadPool
{
private:
    std::vector<std::thread> threads_;
    std::queue<std::function<void()>> taskqueue_;
    std::mutex mutex_;
    std::condition_variable cond_;
    std::atomic_bool stop_;
    std::string tpName_;
public:
    ThreadPool(size_t threadnum,std::string tpname);
    ~ThreadPool();

    void stop();
    void addtask(std::function<void()>);
    size_t threadsize();
    
};