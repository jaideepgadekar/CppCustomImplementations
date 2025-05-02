#include <iostream>

template<typename T,typename Allocator = std::allocator<T>>
class customVector
{
    public:
        customVector():
        data_(nullptr),
        size_(0),
        capacity_(0)
        {
        }

        customVector(const customVector& other):
        size_(other.size_),
        capacity_(other.capacity_),
        allocator_(other.allocator_)
        {
            std::allocator_traits<Allocator>::allocate(allocator_, capacity_);
            for(size_t i = 0; i < other.size_; i++)
            {
                std::allocator_traits<Allocator>::construct( allocator_ , data_ + i,other[i]);
            }
        }

        customVector(const customVector&& other) noexcept:
        data_(other.data_),
        size_(other.size_),
        capacity_(other.capacity_),
        allocator_(std::move(other.allocator_))
        {
            other.data_ = nullptr;
            other.capacity_ = 0;
            other.size_ = 0;
        }
        
        void push_back(T& obj)
        {
            if(capacity_ == size_)
            {
                reserve(capacity_ > 0?2*capacity_:1);
            }
            std::allocator_traits<Allocator>::construct(allocator_,data_ + size_,obj);
            size_++;
        }

        void reserve(size_t size)
        {
            if(size > capacity_)
            {
              T* data = std::allocator_traits<Allocator>::allocate(allocator_, size);
              for(int i = 0; i < size_; i++)
              {
                  std::allocator_traits<Allocator>::construct(allocator_,data + i,std::move(data_[i]));
                  std::allocator_traits<Allocator>::destroy(allocator_,data_ + i);
              }
              std::allocator_traits<Allocator>::deallocate(allocator_,data_,capacity_);
              data_ = data;
              capacity_ = size;
            }
        }

        T& operator[](size_t i)
        {
            if(i > size_)
            {
                throw std::out_of_range("Index out of range");
            }
            return data_[i];
        }

        void pop_back()
        {
            if(size_ == 0)
            {
                throw std::out_of_range("Vector is Empty");
            }

            std::allocator_traits<Allocator>::destroy(allocator_ ,data_ + --size_);
        }

        void clear()
        {
            for(size_t i = 0; i < size_; i++)
            {
                std::allocator_traits<Allocator>::destroy(allocator_ ,data_ + i);
            }
            std::allocator_traits<Allocator>::deallocate(allocator_ ,data_,capacity_);
            size_ = 0;
            capacity_ = 0;
            data_ = nullptr;
        }

        size_t size() noexcept
        {
            return size_;
        }

        
    private:
      T* data_;
      size_t size_;
      size_t capacity_;
      Allocator allocator_;
};



int main()
{
    customVector<int> myVec;
    for(int i = 0; i < 5; i++)
    {
        myVec.push_back(i);
    }

    std::cout << "size: " << myVec.size() << "\n";
    for(int i = 0; i < myVec.size(); i++)
    {
        std::cout << myVec[i] << " ";
    }

    std::cout << "\n";
    return 0;
}
