#include <iostream>
#include <map>
#include <priority_queue>
#include <Slot.h>
#include <Utils.h>
class Floor
{
   public:
      Floor(int[][][] parkingLot, int index):
      m_floorIndex(index)
      { 
          auto& parkingMat = parkingLot[index];
          for(int i = 0; i < parkingMat.size(); i++)
          {
              for(int j = 0; j < parkingMat[i].size(); j++)
              {
                  if(parkingMat[i][j] == 2)
                  {
                      m_Slots[VehicleType::Two].push_back(Slot(i,j,m_floorIndex));
                      if(m_freeCount.find(VehicleType::Two) == m_freeCount.end())
                      {
                          m_freeCount[VehicleType::Two] = 1;
                      }
                      else {
                          m_freeCount[VehicleType::Two] += 1;
                      }
                  }
                  else if(parkingMat[i][j] == 4)
                  {  
                      m_Slots[VehicleType::Four].push_back(Slot(i,j,m_floorIndex));
                      if(m_freeCount.find(VehicleType::Four) == m_freeCount.end())
                      {
                          m_freeCount[VehicleType::Four] = 1;
                      }
                      else {
                          m_freeCount[VehicleType::Four] += 1;
                      }
                  }
              }
          }
      }
      
      void removeVehicleFromSlot(const Slot& a)
      {
          auto type = a.getType();
          m_freeCount[type]++;
          return;
      }

      void addedVehicleToSlot(const Slot& a)
      {
          auto type = a.getType();
          m_freeCount[type]--;
          return;
      }

      Slot& getNextSlot(VehicleType type)
      {
          auto& slotVec = m_Slots[type];
          for(auto& slot: slotVec)
          {
              if(slot.isAvailable())
              {
                  return slot;
              }
          }
      }
      
      int getFreeCount(VehicleType type)
      {
          return m_freeCount[type];
      }
      
   private:
      int m_floorIndex;
      std::map<VehicleType,std::vector<Slot>> m_Slots;
      std::map<VehicleType,int> m_freeCount;
}
