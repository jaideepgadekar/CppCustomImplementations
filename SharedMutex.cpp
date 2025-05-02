#include <iostream>
#include <atomic>
#include <thread>
#include <chrono>
using namespace std::literals;
class Latch 
{
public:
    Latch(const int counter):
    m_counter(counter),
    m_flag(false)
    {}
    
    Latch(const Latch& other) = delete;
    Latch& operator=(const Latch& other) = delete;
  
    void arrive_and_wait()
    {
        m_counter--;
        if(m_counter == 0)
        {
            m_flag = true;
            m_flag.notify_all();
        }
        else 
        {
           m_flag.wait(false);
        }
    }
    
      
    private:
      std::atomic<int> m_counter;
      std::atomic<bool> m_flag;
};


class SharedMutex
{   public:
       SharedMutex() = default;
       ~SharedMutex() = default;

       SharedMutex& operator=(const SharedMutex& other) = delete;
       SharedMutex(const SharedMutex& other) = delete;

       void lock() // Writer Lock
       {
           int expected = 0;
           while(!m_flag.compare_exchange_strong(expected,-1,std::memory_order_acquire))
           {
              expected = 0;
           }
       }
      
       void unlock()
       {
          m_flag.store(0,std::memory_order_release);
       }   

       void shared_lock()
       {
          int expected = m_flag.load(std::memory_order_relaxed);
          while(!m_flag.compare_exchange_strong(expected,expected + 1,std::memory_order_acquire))
          {
              while(m_flag.load(std::memory_order_relaxed) == -1);
              expected = m_flag.load(std::memory_order_relaxed);
          }
       }

       void shared_unlock()
       {
          m_flag.fetch_sub(1,std::memory_order_release);
       }

    private:
      std::atomic<int> m_flag{0};
};
Latch myLatch{10};

void Reader(SharedMutex& mutex, int& counter)
{
    myLatch.arrive_and_wait();
    mutex.shared_lock();
    std::this_thread::sleep_for(1s);
    std::cout << "Thread: " << std::this_thread::get_id() << " " << counter << "\n";
    mutex.shared_unlock();
}

void Writer(SharedMutex& mutex, int& counter)
{
    myLatch.arrive_and_wait();
    for(int i = 0; i < 10; i++)
    {
        mutex.lock();
        std::cout << "Writer Thread Incremented Value \n";
        counter++;
        mutex.unlock();
    }
}




int main()
{
    auto mutex = SharedMutex();
    int counter = 0;

    std::thread threads[10];
    threads[0] = std::thread(Writer,std::ref(mutex),std::ref(counter));
    for(int i = 1; i < 10; i++)
    {
        threads[i] = std::thread(Reader,std::ref(mutex), std::ref(counter));
    }
    
   for(int i = 0; i < 10; i++)
   {
      threads[i].join();
  }
}
