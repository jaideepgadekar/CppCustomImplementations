#include <iostream>


void* operator new(size_t size)
{
    std::cout << "Allocating size: " << size << "\n";
    void* memory = std::malloc(size);
    return memory;
}

void operator delete(void* ptr) noexcept
{
    std::cout << "Deleting Data: " << sizeof(ptr) << "\n";
    std::free(ptr);
    return;
}

template <typename T>
struct ControlBlock
{
    ControlBlock(T* obj):
    obj_(obj),
    shared_count(1),
    weak_count(0)
    {
    }
  
    ~ControlBlock()
    {
        if(obj_)
        {
            std::cout << "Deleting object \n";
            delete obj_;
        }
    }
    T* obj_;
    int shared_count;
    int weak_count;
};

template <typename T>
class SharedPtr
{
    template <typename U>
    friend class WeakPtr;
    public:
        SharedPtr():m_block(nullptr)
        {}

        SharedPtr(T* obj = nullptr)
        {
            if(obj != nullptr)
            {
                m_block = new ControlBlock(obj);
            }
        }   

        SharedPtr(const SharedPtr& other)
        {
            m_block = other.m_block;
            m_block->shared_count++;
        } 

        SharedPtr(SharedPtr&& other) noexcept
        {
            m_block = other.m_block;
            other.m_block = nullptr;
        }

        SharedPtr(ControlBlock<T>* otherBlock):
        m_block(otherBlock)
        {
            if(m_block)
            {
                m_block->shared_count++;
            }
        }

        SharedPtr& operator=(const SharedPtr& other)
        {
            if(this == &other)
            {
                return *this;
            }
            cleanup();
            m_block = other.m_block;
            if(m_block)
            {
              m_block->shared_count++;
            }
        } 

        SharedPtr& operator=(SharedPtr&& other) noexcept
        {
            if(this == &other)
            {
                return *this;
            }
            cleanup();
            m_block = other.m_block;
            other.m_block = nullptr;
        }
        
        ~SharedPtr()
        {
            cleanup();
        }
        
        int getRefCount() const
        {
            return m_block?m_block->shared_count:0;
        }

        T& operator*() 
        {
            return  *(m_block->obj_);
        }
        
        T* operator->()
        {
            return m_block->obj_;
        }

    private:
        void cleanup()
        {
            if(!m_block)
            {
                return;
            }
            m_block->shared_count--;
            
            if(m_block->shared_count == 0)
            {
                delete m_block->obj_;
                if(m_block->weak_count == 0)
                {
                    delete m_block;
                }
            }
            
        }
        ControlBlock<T>* m_block;
};

template<typename T, typename... Args>
SharedPtr<T> make_shared(Args&&... args)
{
    T* obj = new T(std::forward<Args>(args)...);
    return SharedPtr(obj);
}

template<typename T>
class WeakPtr
{
  public:
    WeakPtr():
    m_block(nullptr)
    {}
    WeakPtr(const SharedPtr<T>& other)
    {
        m_block = other.m_block;
        if(m_block)
        {
            m_block->weak_count++;
        }
    }
    
    WeakPtr(const WeakPtr<T>& other)
    {
        m_block = other.m_block;
        if(m_block)
        {
          m_block->weak_count++;
        }
    }
    
    WeakPtr(WeakPtr<T>&& other) noexcept
    {
        m_block = other.m_block;
        other.m_block = nullptr;
    }
    ~WeakPtr()
    {
        cleanup();
    }
    
    bool expired() const
    {
        return !m_block || (m_block->shared_count == 0);
    }

    SharedPtr<T> lock()
    {
        return (m_block && m_block->shared_count > 0)?SharedPtr<T>(m_block):SharedPtr<T>();
    }
    
    private:
      void cleanup()
      {
          if(!m_block)
          {
              return;
          }
          m_block->weak_count--;
          if(m_block->shared_count == 0 && m_block->weak_count == 0)
        {
            delete m_block;
        }
        m_block = nullptr;
      }
      
      ControlBlock<T>* m_block;
};



class Data
{
  public:
    Data(int m, std::string name):
    m_(m),
    name_(name)
    {
    }
    int m_;
    std::string name_;
};

int main()
{
    auto sharedData = make_shared<Data>(1,"Jaideep");
    std::cout << " RefCount: " << sharedData.getRefCount() << " name: " << sharedData->name_ << " value: " << sharedData->m_ << "\n";
    auto weakPtr = WeakPtr(sharedData);
    return 0;
}


