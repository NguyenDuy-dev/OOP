#pragma once

class Vehicle
{
public:
    Vehicle(double initialFuelLiters = 0.0);
    ~Vehicle();

    double getFuelLiters() const;
    double getCargoWeightKg() const;
    bool addCargo(double weightKg);
    bool removeCargo(double weightKg);
    bool addFuel(double liters);

protected:
    bool drive(double distanceKm, double fuelConsumptionPer100Km);

private:
    double m_fuelLiters;
    double m_cargoWeightKg;
};
