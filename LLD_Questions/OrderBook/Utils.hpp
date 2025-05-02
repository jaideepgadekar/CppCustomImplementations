#include <cmath>
#include <limits>


enum class Side{BUY,SELL, None};


struct Order
{
    Order(int orderId, int size, double price,Side side, PriceLevel* level):
    m_OrderId(orderId),
    m_Size(size),
    m_Price(price),
    m_Side(side)
    m_Level(level);
    {
        auto curTail = m_Level->tail;
        if(curTail == nullptr)
        {
            m_Level->head = this;
            m_Level->tail = this;
        }
        else {
           curTail->next = this;
           this->prev = curTail;
           m_Level->tail = this;
        }

        m_Level->m_TotalSize += m_Size;
    }

    int m_OrderId;
    int m_Size;
    int m_Price;
    Side m_Side;
    PriceLevel* m_Level;
    Order* next;
    Order* prev;
};


struct PriceLevel
{
    PriceLevel():
    price(std::numeric_limits<double>::quiet_NaN()),
    head(nullptr),  
    tail(nullptr),
    totalSize(0),
    m_Side(Side::None)
    {}

    PriceLevel(double price, Side side):
    m_Price(price),
    head(nullptr),
    tail(nullptr),
    m_TotalSize(0),
    m_Side(side)
    {}

    ~PriceLevel()
    {
        auto curNode = head;
        while(curNode != nullptr)
        {
            auto temp = curNode;  
            curNode = curNode->next;
            delete temp;
        }
    }
    
    friend bool operator>(const PriceLevel& lhs, const PriceLevel& rhs)
    {
        if(m_Side == Side::BUY)
        {
            return lhs.m_Price > rhs.m_Price;
        }
        else {
            return lhs.m_Price < rhs.m_Price;
        }
    }

    double m_Price;
    Order* head;
    Order* tail;
    int m_TotalSize;
    Side m_Side;
};


