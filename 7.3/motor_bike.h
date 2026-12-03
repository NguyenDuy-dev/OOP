#pragma once
#include "vehicle.h"

class MotorBike : public Vehicle
{
public:
    MotorBike(double initialFuelLiters = 0.0);
    ~MotorBike();
    bool drive(double distanceKm);
};
