#include <iostream>
#include <memory>

class StrategyBase
{ 
    public:
    virtual Slot& getNextSlot() = 0;
    protected:
      StrategyBase()
      {
          std::cout << "UnImplemented";
      }
};


class StrategyOne: public StrategyBase
{
    public:
        virtual Slot& getNextSlot(VehicleType type) override
        {   
            auto lotPtr = ParkingLot::getInstance();
            auto& floorsMap = lotPtr->m_floors;
            for(auto& it:floorsMap)
            {
                auto& floor = it.second;
                if(floor.getFreeCount(type) > 0)
                {
                    auto& slot = floot.getNextSlot(type);
                    return slot;
                }
            }
        }
      
};

class StrategyTwo: public StrategyBase
{
    public:
        virtual Slot& getNextSlot(VehicleType type) override
        {
            int maxFreeCount = 0;
            int FloorNo = -1;
            auto lotPtr = ParkingLot::getInstance();
            auto& floorsMap = lotPtr->m_floors;
            for(auto& it: floorsMap)
            {
                if(it.second.getFreeCount(type) > maxFreeCount)
                {
                    maxFreeCount = it.getFreeCount(type);
                    FloorNo = it.first;
                }
            }
            auto& floor = floorsMap[FloorNo];
            auto& slot = floot.getNextSlot(type);
            return slot;
        }
};
