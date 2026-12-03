#pragma once
#include <iostream>
#include <stdexcept>
#include <string>
#include <sstream>
#include <cmath>
#include "Tokenizer.h"

class Fraction
{
private:
    int _num, _den;
    static int Gcd(int a, int b);
    void normalize();

public:
    static int InstanceCount;

    int getNum() const
    {
        return _num;
    }

    int getDen() const
    {
        return _den;
    }

    void setNum(int num)
    {
        _num = num;
        normalize();
    }

    void setDen(int den)
    {
        if (den == 0)
        {
            throw std::invalid_argument("Denominator cannot be zero.");
        }
        _den = den;
        normalize();
    }

    Fraction();
    Fraction(int num, int den);
    Fraction(const Fraction &other);
    ~Fraction();

    float Value() const;
    std::string ToString() const;
    static Fraction *Parse(std::string line);

    friend std::istream &operator>>(std::istream &inp, Fraction &frac);
    friend std::ostream &operator<<(std::ostream &out, const Fraction &frac);
};
