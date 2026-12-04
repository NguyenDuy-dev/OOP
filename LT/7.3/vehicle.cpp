#include "vehicle.h"
#include <cmath>
#include <stdexcept>

Vehicle::Vehicle(const double initialFuelLiters)
    : m_fuelLiters(initialFuelLiters),
      m_cargoWeightKg(0.0)
{
    if (!std::isfinite(initialFuelLiters) || initialFuelLiters < 0.0)
    {
        throw std::invalid_argument("Initial fuel must be a finite, non-negative value.");
    }
}

Vehicle::~Vehicle()
{
}

double Vehicle::getFuelLiters() const
{
    return m_fuelLiters;
}

double Vehicle::getCargoWeightKg() const
{
    return m_cargoWeightKg;
}

bool Vehicle::addCargo(const double weightKg)
{
    if (!std::isfinite(weightKg) || weightKg <= 0.0)
    {
        return false;
    }

    m_cargoWeightKg += weightKg;
    return true;
}

bool Vehicle::removeCargo(const double weightKg)
{
    if (!std::isfinite(weightKg) || weightKg <= 0.0 || weightKg > m_cargoWeightKg)
    {
        return false;
    }

    m_cargoWeightKg -= weightKg;
    return true;
}

bool Vehicle::addFuel(const double liters)
{
    if (!std::isfinite(liters) || liters <= 0.0)
    {
        return false;
    }

    m_fuelLiters += liters;
    return true;
}

bool Vehicle::drive(const double distanceKm, const double fuelConsumptionPer100Km)
{
    if (!std::isfinite(distanceKm) || distanceKm < 0.0)
    {
        return false;
    }

    const double fuelNeeded = distanceKm * fuelConsumptionPer100Km / 100.0;
    if (fuelNeeded > m_fuelLiters)
    {
        return false;
    }

    m_fuelLiters -= fuelNeeded;
    return true;
}
