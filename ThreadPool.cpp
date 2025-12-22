#include "ThreadPool.h"
#include "Current_Thread.h"

/*
class ThreadPool
{
private:
    std::vector<std::thread> threads_;
    std::queue<std::function<void()>> taskqueue_;
    std::mutex mutex_;
    std::condition_variable cond_;
    std::atomic_bool stop_;
public:
    ThreadPool(size_t threadnum);
    ~ThreadPool();

    void addtask(std::function<void()>);
    
};
*/

ThreadPool::ThreadPool(size_t num,std::string tpname):stop_(false),tpName_(tpname)
{
    for(auto i=0;i<num;i++)
    {
       threads_.emplace_back([this]
        {
            printf("creat %s thread(%d)\n",tpName_.c_str(),current_thread::getcurid());
            while(stop_==false)
            {
                std::function<void()> task;
                {
                    std::unique_lock<std::mutex> lock(mutex_);

                    this->cond_.wait(lock,[&]{return (this->stop_==true)||!this->taskqueue_.empty();});
                    if(this->stop_&&taskqueue_.empty()) return;

                    task=std::move(this->taskqueue_.front()); taskqueue_.pop();    
                }
                printf("%sthread is %d\n",tpName_.c_str(),current_thread::getcurid());
                task();
            }
        }); 
    }
    
}

ThreadPool::~ThreadPool()
{
    stop();
}
void ThreadPool::stop()
{
    if(stop_) return;
    stop_=true;
    cond_.notify_all();
    for(auto &t:threads_)
    {
        t.join();
    }
}
void ThreadPool::addtask(std::function<void()> fn)
{
    {
        std::lock_guard<std::mutex> lock(mutex_);
        taskqueue_.emplace(std::move(fn));
    }
    cond_.notify_one();
}

size_t ThreadPool::threadsize()
{
    return threads_.size();
}