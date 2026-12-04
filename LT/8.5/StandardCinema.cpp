#include "StandardCinema.h"

StandardCinema::StandardCinema(int m, int n) : Cinema(m, n) {}
StandardCinema::~StandardCinema() {}

double StandardCinema::getPrice(int m, int n, std::string) const
{
    if (!isValid(m, n))
        throw std::invalid_argument("Vi tri khong hop le");

    return std::max(0.0, 10.0 - distanceFromCenter(m) * 0.5);
}
