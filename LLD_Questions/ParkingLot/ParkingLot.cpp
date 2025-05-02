#include <iostream>
#include <map>
class ParkingLot
{
    public:
        friend class StrategyBase;
        static ParkingLot* getInstance()
        {
            if(m_instance == nullptr)
            {
                m_instance = new ParkingLot();
            }
            return m_instance;
        }
        
        
    private:
      ParkingLot();
      ~ParkingLot();
      static ParkingLot* m_instance;
      std::map<int, Floor> m_floors;
      std::map<StrategyType,std::unique_ptr<StrategyBase>> m_Strategies;
}
