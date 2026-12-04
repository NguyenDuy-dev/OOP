#include "motor_bike.h"
#include "truck.h"
#include <iomanip>
#include <iostream>

int main()
{
    MotorBike motorBike(10.0f);
    motorBike.addCargo(20.0f);
    motorBike.drive(100.0f);

    Truck truck(100.0f);
    truck.addCargo(2000.0f);
    truck.drive(100.0f);

    std::cout << std::fixed << std::setprecision(2)
              << "Motorbike fuel remaining: " << motorBike.getFuelLiters() << " L\n"
              << "Truck fuel remaining: " << truck.getFuelLiters() << " L\n";
    return 0;
}
