#include "truck.h"

Truck::Truck(const double initialFuelLiters)
    : Vehicle(initialFuelLiters)
{
}

Truck::~Truck()
{
}

bool Truck::drive(const double distanceKm)
{
    const double fuelConsumptionPer100Km = 20.0 + getCargoWeightKg() / 1000.0;
    return Vehicle::drive(distanceKm, fuelConsumptionPer100Km);
}
