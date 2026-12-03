#pragma once
#include "vehicle.h"

class Truck : public Vehicle
{
public:
    Truck(double initialFuelLiters = 0.0);
    ~Truck();
    bool drive(double distanceKm);
};
