#include <iostream>
#include <string>
#include <vector>
#include <ranges>

template<typename T>
class UniquePtr
{
    public:
      UniquePtr(T* obj)
      {
          obj_ = obj;
      }

      UniquePtr(const UniquePtr& other) = delete;
      UniquePtr& operator=(const UniquePtr& other) = delete;
      
      UniquePtr(UniquePtr&& other) noexcept
      {
          obj_ = other.obj_;
          other.obj_ = nullptr;
      }

      ~UniquePtr()
      {
          delete obj_;
      }
      
      UniquePtr& operator=(UniquePtr&& other) noexcept
      {
          delete obj_;
          obj_ = other.obj_;
          other.obj_ = nullptr;
      }

      T* operator->()
      {
          return obj_;
      }

      T& operator*()
      {
        return *obj_;
      }
    
    private:
      T* obj_;
}; 


template<typename T,typename... Args>
UniquePtr<T> makeUnique(Args&& ...args)
{
    T* obj = new T(std::forward<Args>(args)...);
    return UniquePtr(obj);
}

struct MyObject
{
    int obj_;
    std::string name_;
    
    MyObject(int obj, std::string name):
    obj_(obj),
    name_(name)
    {
    }
};

int main()
{
   auto ptr = makeUnique<MyObject>(10, "jaideep");
   std::cout << ptr->obj_ << " " << ptr->name_ << "\n";

}

