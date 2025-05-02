#include <iostream>
#include <thread>
#include <mutex>

template<typename T>
struct Node
{
    Node(T val):
    val_(val),
    next_(nullptr)
    {
    }

    T val_;
    Node<T>* next_ = nullptr;
};


template<typename T>
class Stack
{
    public:
        Stack():
        m_head(nullptr)
        { 
        }
        
        void push(T& val)
        {
            Node<T>* node = new Node<T>(val);
            {
                std::lock_guard<std::mutex> lock(m_);
                node->next_ = m_head;
                m_head = node;
                var_.notify_one();
            }
        }

        void wait_and_pop(T& val)
        {
            std::unique_lock<std::mutex> lock(m_);
            var_.wait(lock,[this]{return m_head != nullptr;});
            Node<T>* tmp = m_head;
            val = std::move(m_head->val_);
            m_head = m_head->next_;
            delete tmp;
        }

        bool empty() const
        {
            std::lock_guard<std::mutex> lock(m_);
            return (m_head == nullptr);
        }

    private:
      mutable std::mutex m_;
      std::condition_variable var_;
      Node<T>* m_head;
    
};

void pushElements(Stack<int>& stack)
{
    for(int i = 1; i <= 5; i++)
    { 
        stack.push(i);
    }
}

void popElements(Stack<int>& stack)
{
    int i = 5;
    while(i--)
    {
        int tmp;
        stack.wait_and_pop(tmp);
        std::cout << tmp << " ";
    }
    std::cout << "\n";
}

int main()
{
  Stack<int> myStack;
    std::thread thread1(pushElements,std::ref(myStack));
    std::thread thread2(popElements, std::ref(myStack));
    
    if(thread1.joinable())
    {
        thread1.join();
    }
    
    if(thread2.joinable())
    {
        thread2.join();
    }
    std::cout << std::boolalpha << myStack.empty() << "\n";
    return 0;

}
