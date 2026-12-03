#include "VipCinema.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>

VipCinema::VipCinema(int m, int n) : Cinema(m, n) {}
VipCinema::~VipCinema() {}

double VipCinema::getPrice(int m, int n, std::string day) const
{
    if (!isValid(m, n))
        throw std::invalid_argument("Vi tri khong hop le");

    double price = std::max(0.0, 15.0 - distanceFromCenter(m) * 0.5);
    for (char& character : day)
        character = static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
    if (day == "thursday")
        price *= 0.8;

    return price;
}