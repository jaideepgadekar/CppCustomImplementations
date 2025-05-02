#include <iostream>

class Slot
{
    public:
        Slot(int row, int col, int floor, VehicleType type):
        m_isAvailable(false),
        m_row(row),
        m_col(col),
        m_floor(floor),
        m_vehicleType(type)
        {
        }
        
        bool isAvailable()
        {
            return m_isAvailable;
        }
        bool book(const Vehicle& vehicle)
        {
            if(!m_isAvailable)
            {
                return false;
            }
            m_isAvailable = false;
            m_vehicle = vehicle;
            return true;
        }

        VehicleType getType()
        {
            return m_vehicleType;
        }

    private:
        bool m_isAvailable;
        const Vehicle& m_vehicle;
        int m_floor;
        int m_row;
        int m_col;
        VehicleType m_vehicleType;
};


struct SlotComparator
{
    bool operator()(const Slot& a, const Slot& b)
    {
        if(a.m_floor != b.m_floor)
        {
            return a.m_floor < b.m_floor;
        }
        
        if(a.m_row != b.m_row)
        {
            return a.m_row < b.m_row;
        }

        return a.m_col < b.m_col;
    }
};
