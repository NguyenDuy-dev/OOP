#include <iostream>
#include <stdexcept>
#pragma once

class Fraction
{
private:
    int _num;
    int _den;

public:
    Fraction();
    Fraction(int x, int y);

    Fraction operator+(const Fraction &other);
    Fraction operator*(const Fraction &other);
    Fraction operator-(const Fraction &other);

    bool operator>(const Fraction &other);
    bool operator<(const Fraction &other);
    bool operator==(const Fraction &other);
    bool operator>=(const Fraction &other);
    bool operator<=(const Fraction &other);
    bool operator!=(const Fraction &other);

    Fraction &operator=(const Fraction &other);
    Fraction &operator+=(const Fraction &other);
    Fraction &operator*=(const Fraction &other);

    Fraction &operator++();
    Fraction operator++(int);
    Fraction &operator--();
    Fraction operator--(int);

    operator float();
    operator int();

    friend std::istream &operator>>(std::istream &input, Fraction &value);
    friend std::ostream &operator<<(std::ostream &output, const Fraction &value);
};