#include <iostream>
#include <thread>
#include <atomic>


template<typename T>
class SPSCQueue
{
    public:
        SPSCQueue(uint32_t size):
        size_(size),
        data_(new T[size]),
        m_head(0),
        m_tail(0)
        {
        }

        ~SPSCQueue()
        {
            delete[] data_;
        }

        bool TryPushMove(T&& obj)
        {
            m_tail.load(std::memory_order_relaxed);
            if(m_tail != m_head.load(std::memory_order_acquire))
            {
                data_[m_tail] = std::move(obj);
                m_tail = (m_tail + 1)%(size_);
                return true;
            }

            return false;
        }

        bool TryPopMove(T& obj)
        {
            m_head.load(std::memory_order_relaxed);
            if(m_head != m_tail.load(std::memory_order_acquire))
            { 
                obj = std::move(data_[m_head]);
                m_head = (m_head + 1)&(size_ + 1);
                return true;
            }
            return false;
        }

    private:
      const uint32_t size_;
      T* data_;
      std::atomic<uint64_t> m_head;
      std::atomic<uint64_t> m_tail;
};
