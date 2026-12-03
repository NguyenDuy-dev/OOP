#include "motor_bike.h"

MotorBike::MotorBike(const double initialFuelLiters)
    : Vehicle(initialFuelLiters)
{
}

MotorBike::~MotorBike()
{
}

bool MotorBike::drive(const double distanceKm)
{
    const double fuelConsumptionPer100Km = 2.0 + getCargoWeightKg() * 0.1 / 10.0;
    return Vehicle::drive(distanceKm, fuelConsumptionPer100Km);
}
