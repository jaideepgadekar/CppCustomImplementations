#include <iostream>
#include <cassert>

template<typename T>
class StackedLinkedList
{
  public:
      StackedLinkedList() = default;
      StackedLinkedList(const StackedLinkedList& other) = delete;
      ~StackedLinkedList() = default;
      struct Node
      {
          T data;
          Node* next = nullptr;
      };

    void push(Node* node)
    {
        node->next =m_head;
        m_head = node;
    }

    Node* pop()
    {
        if(m_head)
        {
            auto oldHead = m_head;
            m_head = m_head->next;
            return oldHead;
        }
        return nullptr;
    }
  private:
    Node* m_head;    
    
};



class MemoryPool
{
    public:
        struct FreeHeader
        { 
        };
        using Node = StackedLinkedList<FreeHeader>::Node;
        MemoryPool(size_t capacity, size_t chunkSize):
        mArr(capacity),
        m_Capacity(capacity),
        m_freeList(),
        m_chunkSize(chunkSize),
        m_usedSize(0)
        {
            assert(capacity%chunkSize == 0);
            int totalChunks = capacity/chunkSize;
            for(int i = 0; i < totalChunks; i++)
            {
                auto curHead = reinterpret_cast<Node*>(mArr.data() + i*chunkSize);
                m_freeList.push(curHead);
            }
        }

        void* allocate(std::size_t size, std::size_t alignment)
        {
            std::cout << "Allocated Size:" << size << "\n";
            assert(size == m_chunkSize);
            if(m_usedSize == m_Capacity)
            {
                return nullptr;
            }
            Node* curNode = m_freeList.pop();
            m_usedSize += size;
            return reinterpret_cast<void*>(curNode);
        } 

        void free(void* ptr)
        {
            std::cout << "Freed Ptr \n";
            auto curNode = reinterpret_cast<Node*>(ptr);
            m_usedSize -= m_chunkSize;
            m_freeList.push(curNode);
        }
        
        std::size_t getUsedMemory() const 
        {
            return m_usedSize;
        }

    private:
        std::vector<std::byte> mArr;
        size_t                  m_Capacity;
        StackedLinkedList<FreeHeader> m_freeList;
        size_t                  m_chunkSize;
        size_t                  m_usedSize;
};

int main()
{
    auto curPool = MemoryPool(64,8);
    auto tmpVal = new(curPool.allocate(8,8)) int{3};  
    auto tmpVal2  = new(curPool.allocate(8,8)) int{4};
    std::cout << *tmpVal << " \n";
    std::cout << "MemoryUsed: " << curPool.getUsedMemory() << "\n";
    curPool.free(reinterpret_cast<void*>(tmpVal));
}
