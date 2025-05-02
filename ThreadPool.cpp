#include <iostream>
#include <functional>
#include <mutex>
#include <thread>


class ThreadPool
{
    public:
      ThreadPool(int threads):
      mThreads(threads)
      {

      }
      void Start()
      {
          m_threads = std::min(m_threads,std::thread::hardware_concurrency());
          for(int i = 0; i < m_threads; i++)
          {
              mThreads.emplace_back(std::thread(&ThreadPool::ThreadLoop, this));
          }
        
      }

      void ThreadLoop()
      {
          while(true)
          {
              std::functional<void()> job;
              {
                  std::unique_lock<std::mutex> lock(queue_mutex);
                  mVar.wait(lock,[this]{ return !mJobs.empty() || shouldTerminate;});
                  if(shouldTerminate)
                  {
                      return;
                  }
                  
                  job = jobs.top();
                  jobs.pop();
              }
              job();
          }
      }
      void Stop()
      {
          {        
            std::unique_lock<std::mutex> lock(queue_mutex);
            shouldTerminate = true;
          }
          mVar.notify_all();
          for(auto& thread:mThreads)
          {
              thread.join();
          }
          threads.clear();
      }
      void QueueJob(const std::function<void()>& job)
      {
          {
          std::unique_lock<std::mutex> lock(queue_mutex);
          jobs.push(job);
          }
          mVar.notify_one();
      }
      bool busy();
      

    private:
      int numThreads;
      bool shouldTerminate = false;
      std::mutex queue_mutex;
      std::condition_variable mVar;
      std::vector<std::thread> mThreads;
      std::queue<std::function<void()>> mJobs;
}
