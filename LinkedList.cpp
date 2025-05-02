#include <iostream>
#include <vector>

template<typename T>
struct Node
{
    Node(const T& objData):
    obj(objData)
    {
    }

    Node(T&& objData) noexcept:
    obj(std::move(objData))
    {
    }

    T obj;
    Node* next = nullptr;
};


template<typename T>
class LinkedList
{
    public:
        LinkedList():
        head(nullptr),
        tail(nullptr),
        size(0)
        {}

        ~LinkedList()
        {
            Node<T>* currNode = head;
            while(currNode != nullptr)
            {
                auto tmp = currNode;
                currNode = currNode->next;
                delete tmp;
            }
            head = nullptr;
            tail = nullptr;
        }
        void insertHead(const T& data)
        {
            size++;
            auto node = new Node(data);
            if(head != nullptr)
            {
                node->next = head;
                head = node;
                return;
            }
            head = node;
            tail = node;
            return;
        } 
        
        void insertTail(const T& data)
        {
            size++;
            auto node = new Node(data);
            if(tail == nullptr)
            {
                head = tail = node;
                return;
            }
            tail->next = node;
            tail = node;
        }

        bool remove(int i)
        {
            if(i >= size)
            {
                return false;
            }
              
            auto currNode = head;
            Node<T>* prevNode = nullptr;
            while(currNode != nullptr and i > 0)
            {
                i--;
                prevNode = currNode;
                currNode = currNode->next;
            }

            if(prevNode != nullptr)
            {
                prevNode->next = currNode->next;
                delete currNode;
                if(i == size-1)
                {
                    tail = prevNode;
                }
            }
            else {
                head = currNode->next;
                delete currNode;
            }
            size--;
            return true;
        }


        bool get(int i, T& obj)
        {
            if(i >= size)
            {
                return false;
            }
            
            auto currNode = head;
            while(currNode != nullptr and i > 0)
            {
                i--;
                currNode = currNode->next;
            } 
            
            obj = currNode->obj;
            return true;
        }

        std::vector<T> getValues()
        {
            std::vector<T> values(size);
            auto currNode = head;
            int i = 0;
            while(currNode != nullptr)
            {
                values[i++] = currNode->obj;
                currNode = currNode->next;
            }

            return values;
        }

    private:
        Node<T>* head;
        Node<T>* tail;
        size_t size;
};


int main()
{
    LinkedList<int> myList;
    myList.insertHead(10);
    myList.insertTail(20);
    myList.insertHead(5);
    myList.insertTail(40);
    int tmp;
    std::cout << std::boolalpha;
    std::cout << "Value at 2nd ind: " << myList.get(2,tmp) << " " << tmp << "\n";
    std::cout << "Removing at 2nd ind: " << myList.remove(2) << "\n";
    std::vector<int> valuesLeft = myList.getValues();
    std::cout << "Vector: ";
    for(int i = 0; i < valuesLeft.size(); i++)
    {
        std::cout << valuesLeft[i] << " ";
    }
    std::cout << "\n";
    
}
