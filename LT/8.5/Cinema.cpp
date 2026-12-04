
#include "Cinema.h"

#include <algorithm>
#include <cstdlib>
#include <stdexcept>

Cinema::Cinema() : _row(0), _col(0), _totalPrice(0) {}
Cinema::Cinema(int m, int n) : _row(m), _col(n), _totalPrice(0)
{
    _availableSeat.resize(m + 3, std::vector<bool>(n + 3, true));
}
Cinema::~Cinema()
{
    _row = 0;
    _col = 0;
    _totalPrice = 0;
    _availableSeat.clear();
}

bool Cinema::isValid(int m, int n) const
{
    return (m >= 1 && m <= _row && n >= 1 && n <= _col);
}

bool Cinema::isEmpty(int m, int n) const
{
    return (isValid(m, n) && _availableSeat[m][n]);
}

int Cinema::distanceFromCenter(int m) const
{
    if (!isValid(m, 1))
        throw std::invalid_argument("So hang khong hop le");

    int center1 = (_row + 1) / 2;
    int center2 = (_row + 2) / 2;

    return std::min(abs(center1 - m), abs(center2 - m));
}

double Cinema::getPrice(int, int, std::string) const
{
    return 0;
}

bool Cinema::book(int m, int n, std::string day)
{
    if (!isEmpty(m, n))
        return false;

    _totalPrice += getPrice(m, n, day);
    _availableSeat[m][n] = false;

    return true;
}

double Cinema::getTotal() const
{
    return _totalPrice;
}
