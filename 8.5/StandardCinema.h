#pragma once
#include "Cinema.h"

class StandardCinema : public Cinema
{
public:
    StandardCinema(int m, int n);
    ~StandardCinema();

    double getPrice(int m, int n, std::string day = "") const override;
};