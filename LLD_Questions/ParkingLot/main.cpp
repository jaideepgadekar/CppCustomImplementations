#include <iostream>

int main()
{
    int floors,rows, cols;
    std::cout << "specify floors, rows and cols \n";
    std::cin >> floors >> rows >> cols;
    int parkingLot[floors][rows][cols];

    for(int i = 0; i < floors; i++)
    {
        for(int j = 0; j < rows; j++)
        {
            for(int k = 0; k < cols; k++)
            {
                cin >> parkingLot[i][j][k];
            } 
        }
    }

    ParkingLot* parkingLot = ParkingLot::getInstance();
    parkingLot->init(floors, rows, cols, parkingLot);
    
    Vehicle vehicle1;
    vehicle1.setType(VehicleType::Two);
    vehicle1.setNumber(1001);
    
    parkingLot->park(vehicle1,Strategy::One);

  
}
