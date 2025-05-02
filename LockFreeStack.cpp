#include <iostream>
#include <memory>
#include <thread>

template<typename T>
struct Node
{
    Node(const T& obj):
    data(obj),
    next(nullptr)
    {
    }
    T data;
    Node<T>* next = nullptr;
};

template<typename T>
class LockFreeStack
{
    public:
        LockFreeStack():
        m_head(nullptr)
        {
        }
      
        LockFreeStack(const LockFreeStack& other) = delete;
        LockFreeStack& operator=(const LockFreeStack& other) = delete;
        void push(const T& data)
        {
            Node<T>* node = new Node<T>(data);
            node->next = m_head.load(std::memory_order_relaxed);
            while(!m_head.compare_exchange_weak(node->next,node,std::memory_order_release,std::memory_order_relaxed));
        } 

        void pop()
        {
            Node<T>* tmp = m_head.load(std::memory_order_relaxed);
            while(!m_head.compare_exchange_weak(tmp,tmp->next,std::memory_order_release, std::memory_order_relaxed));
            delete tmp;
        }

        T& top()
        {
            Node<T>* tmp = m_head.load(std::memory_order_acquire);
            return tmp->data;
        }

    private:
      std::atomic<Node<T>*> m_head;
}

