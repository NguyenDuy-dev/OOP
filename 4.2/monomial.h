#include <iostream>
#include <stdexcept>
#pragma once

class Monomial
{
private:
    double _coeff;
    int _exp;

public:
    Monomial();
    Monomial(double coeff, int exp);
    Monomial(const Monomial &other);

    Monomial operator+(const Monomial &other);
    Monomial operator*(const Monomial &other);
    Monomial operator-(const Monomial &other);

    bool operator>(const Monomial &other);
    bool operator<(const Monomial &other);
    bool operator==(const Monomial &other);
    bool operator!=(const Monomial &other);
    bool operator<=(const Monomial &other);
    bool operator>=(const Monomial &other);

    Monomial &operator=(const Monomial &other);
    Monomial &operator+=(const Monomial &other);
    Monomial &operator*=(const Monomial &other);
    Monomial &operator-=(const Monomial &other);

    Monomial &operator++();
    Monomial operator++(int);
    Monomial &operator--();
    Monomial operator--(int);

    Monomial operator!();

    friend std::istream &operator>>(std::istream &input, Monomial &value);
    friend std::ostream &operator<<(std::ostream &output, const Monomial &value);
};