#include <iostream>
#include <atomic>
#include <thread>

class SpinLock
{
    public:
      
      void lock()
      {
          while(flag.test_and_set(std::memory_order_acquire));
      }

      void unlock()
      {
          flag.clear(std::memory_order_release);
      }
    private:
      std::atomic_flag flag = ATOMIC_FLAG_INIT;
};

int counter = 0;
SpinLock lock;
void increment()
{
    for(int i = 0; i < 10; i++)
   {
      lock.lock();
      counter++;
      lock.unlock();
   }
}

int main()
{
    std::thread t1(increment);
    std::thread t2(increment);

    t1.join();
    t2.join();    
    std::cout << counter << "\n";
}
