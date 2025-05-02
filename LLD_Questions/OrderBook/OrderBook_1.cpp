#include <map>
#include <memory>
#include "Utils.hpp"

class OrderBook
{
    OrderBook() = default;

    void addOrder(int orderId, double price, int size, OrderSide side)
    {
        if(side == Side::BUY)
        {
            if(price < m_bidLevels.begin()->m_Price)
            {
                return;
            }
            
            if(m_bidLevels.find(price) != m_bidLevels.end())
            {
                auto priceLevelPtr = m_bidLevels[price];
            }
            else if(m_bidLevels.size() < BOOK_DEPTH)
            {
                m_bidLevels[price] = std::make_shared<PriceLevel>(price,side);
            }
            else if(price > m_bidLevels.begin()->m_Price)
            {
                m_bidLevels.erase(m_bidLevels.begin());
                m_bidLevels[price] = std::make_shared<PriceLevel>(price,side);
            }
          
            auto newOrder = new Order(orderId,price,size,side,m_bidLevels[price].get());

          
        }
    }

    
    void deleteOrder(int orderId, double price, Side side)
    {
        //Find the PriceLevel 
        // Iterate through the head to tail and find order matching orderid and delete that order and update the linkedList;
    }

    void modifyOrder(int orderId,double curPrice, double newPrice, Side side)
    {
        //Find priceLevel,
    //  Remove from that priceLevel 
    //      Add to new Price Level 
    }

    void modifyOrder(int orderId, double price, int size);
    void deleteOrder(int orderId);

    double getBestBid();
    double getBestAsk();
    double getBidAtLevel();
    double getAskAtLevel();
    int getSizeAtLevel();
    int getSizeAtLevel();

    private:
        static constexpr int BOOK_DEPTH = 10;
        std::map<double, std::unique_ptr<PriceLevel>> m_bidLevels;
        std::map<double, std::unique_ptr<PriceLevel>> m_askLevels;
};
