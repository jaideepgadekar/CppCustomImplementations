#include <vector>
#include <limits>
enum class Side{BUY,SELL,None};

struct Order
{
    int m_orderId;
    double m_Price;
    int m_Quantity;
    Side m_Side;

    int m_nextInd;
    int m_prevInd;
};

struct PriceLevel
{
    PriceLevel():
    m_Price(std::numeric_limits<double>::quiet_NaN()),  
    m_Side(Side::None)
    {
        m_OrderArr.resize(ARRSIZE);
    }

    PriceLevel(double price, Side side):
    m_Price(price),
    m_Side(side),
    {
        m_OrderArr.resize(ARRSIZE);
    }

    double m_Price;
    Side m_Side;
    std::vector<Order> m_OrderArr;
    static constexpr int ARRSIZE = 1024;
};

class OrderBook2
{
    public:
      OrderBook2():
      m_bidStart(-1),
      m_bidEnd(-1),
      m_askStart(-1),
      m_askEnd(-1),
      m_bestBid(std::numeric_limits<double>::quiet_NaN()),
      m_bestAsk(std::numeric_limits<double>::quiet_NaN()),
      m_worstBid(std::numeric_limits<double>::quiet_NaN()),
      m_worstAsk(std::numeric_limits<double>::quiet_NaN())
      {
          m_bids.resize(BOOKDEPTH);
          m_asks.resize(BOOKDEPTH);
      }

      void AddOrder(int orderID, )
   
    private:
      static constexpr int BOOKDEPTH = 10;
      std::vector<PriceLevel> m_bids;
      std::vector<PriceLevel> m_asks;
      int m_bidStart;
      int m_bidEnd;
      int m_askStart;
      int m_askEnd;
      double m_bestBid;
      double m_worstBid;  
      double m_bestAsk;
      double m_worstAsk;
      double m_tickSize;
};
