#include <iostream>
#include <future>
#include <queue>
#include <mutex>
#include <thread>
#include <condition_variable>
template <typename T>
class ThreadPool
{
    public:
    ThreadPool(std::optional<int> threadCount)
    {
        int hardwareAllowed = std::thread::hardware_concurrency();
        if(threadCount.has_value())
        {
            std::cout << threadCount.value() << " ";
            numThreads = std::min(threadCount.value(),hardwareAllowed);
        }
        else {
            numThreads = std::thread::hardware_concurrency;
        }

    }

    void Start()
    {
        for(int i = 0; i < numThreads; i++)
        {
            mThreads.emplace_back(&ThreadPool::runThread);
        }
    }

    void Stop()
    {
        for(int i = 0; i < numThreads; i++  )
        {
            auto stopToken = mThreads[i].request_stop();
        }
    }

    std::future<T> push(std::packaged_task<T()> task)
    {
        auto res = task.get_future();
        {
          std::unique_lock<std::mutex> lock(m_mutex);
          mJobs.push(task);
        }
        return res;
    }
    
    void runThread(std::stop_token stopToken)
    {
        while(!stopToken.stop_requested())
        {
            std::packaged_task<T()> job;
            { 
                std::unique_lock<std::mutex> lock(m_mutex);
                mVar.wait(lock,[this](){return !mJobs.empty();});
                job = mJobs.front();
                mJobs.pop();
            }
            job();
        }
    }


    private:
      int numThreads;
      std::queue<std::packaged_task<T()>> mJobs;
      std::mutex m_mutex;
      std::condition_variable mVar;
      std::vector<std::jthread> mThreads;
};


int main()
{
    std::optional<int> threads = 20;
    ThreadPool<int> myPool(threads);
    
}
