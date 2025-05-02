#include <iostream>
template <typename T>
class SharedPtr
{
public:
  SharedPtr(T* obj = nullptr)
  {

      std::cout << "Object constructed from T* obj \n";
      if(obj != nullptr)
      {
        obj_ = obj;
        count_ = new int{1};
      }
  }
  
  SharedPtr(const SharedPtr &other)
  {
      obj_ = other.obj_;
      count_ = other.count_;

      if(count_ != nullptr)
      {
          (*count_)++;
      }
  }

  SharedPtr(SharedPtr&& other)
  {
      obj_ = other.obj_;
      count_ = other.count_;
      
      other.obj_ = nullptr;
      other.count_ = nullptr;
      
  }

  SharedPtr& operator=(const SharedPtr &other)
  {
      if(this != &other)
      {
        cleanup();
      }
      obj_ = other.obj_;
      count_ = other.count_;
      if(count_ != nullptr)
      {
        (*count_)++;
      }
  }

  SharedPtr& operator=(const SharedPtr&& other) noexcept
  {
      if(this != &other)
      {
          cleanup();
      } 

      obj_ = other.obj_;
      count_ = other.count_;

      other.obj_ = nullptr;
      other.count_ = nullptr;
  }
  
  T* operator->()
  {
      return obj_;  
  }

  T& operator*()
  {
      return *(obj_);  
  }

  ~SharedPtr()
  {

      std::cout << "Destructor called \n";
      cleanup();
  }

  int getCount()
  {
    if(!count_)
    {
        return 0;
    }
    return *count_;
  }

private:
  void cleanup()
  {
      (*count_)--;
      if(*count_ == 0)
      {
          std::cout << "Cleaning up \n";
          if(obj_ != nullptr)
          {
              delete obj_;
          }
          delete count_;
      }

  }

  T* obj_;
  int* count_;
};


template<typename T,typename... Args>
SharedPtr<T> makeShared(Args&& ...args)
{
    T* obj = new T(std::forward<Args>(args)...);
    SharedPtr myPtr(obj);
    return myPtr;
}


int main()
{
    SharedPtr<int> ptr = makeShared<int>(10);
    auto ptr2 = ptr;
    std::cout << "reference count: " << ptr.getCount() << "\n";
    std::cout << *ptr << "\n";
    
}
