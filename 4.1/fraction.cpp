#include "fraction.h"

Fraction::Fraction() : _num(0), _den(1) {}
Fraction::Fraction(int num, int den) : _num(num), _den(den) {}

Fraction Fraction::operator+(const Fraction &other)
{
    if (other._den == 0 || _den == 0)
    {
        throw std::invalid_argument("Denominator cannot be zero.");
    }

    return Fraction(_num * other._den + other._num * _den, _den * other._den);
}

Fraction Fraction::operator-(const Fraction &other)
{
    if (other._den == 0 || _den == 0)
    {
        throw std::invalid_argument("Denominator cannot be zero.");
    }

    return Fraction(_num * other._den - other._num * _den, _den * other._den);
}

Fraction Fraction::operator*(const Fraction &other)
{
    if (other._den == 0 || _den == 0)
    {
        throw std::invalid_argument("Denominator cannot be zero.");
    }

    return Fraction(_num * other._num, _den * other._den);
}

bool Fraction::operator==(const Fraction &other)
{
    return (1ll * _num * other._den == 1ll * _den * other._num);
}

bool Fraction::operator!=(const Fraction &other)
{
    return !(*this == other);
}

bool Fraction::operator<(const Fraction &other)
{
    return 1LL * _num * other._den < 1LL * other._num * _den;
}

bool Fraction::operator>(const Fraction &other)
{
    return 1LL * _num * other._den > 1LL * other._num * _den;
}

bool Fraction::operator<=(const Fraction &other)
{
    return !(*this > other);
}

bool Fraction::operator>=(const Fraction &other)
{
    return !(*this < other);
}

Fraction &Fraction::operator=(const Fraction &other)
{
    if (other._den == 0 || _den == 0)
    {
        throw std::invalid_argument("Denominator cannot be zero.");
    }

    if (this != &other)
    {
        _num = other._num;
        _den = other._den;
    }

    return *this;
}

Fraction &Fraction::operator+=(const Fraction &other)
{
    if (other._den == 0 || _den == 0)
    {
        throw std::invalid_argument("Denominator cannot be zero.");
    }

    *this = *this + other;
    return *this;
}

Fraction &Fraction::operator*=(const Fraction &other)
{
    if (other._den == 0 || _den == 0)
    {
        throw std::invalid_argument("Denominator cannot be zero.");
    }

    *this = *this * other;
    return *this;
}

Fraction &Fraction::operator++()
{
    Fraction one(1, 1);

    *this = *this + one;

    return *this;
}

Fraction Fraction::operator++(int)
{
    Fraction original(*this);

    ++(*this);

    return original;
}

Fraction &Fraction::operator--()
{
    Fraction one(1, 1);

    *this = *this - one;

    return *this;
}

Fraction Fraction::operator--(int)
{
    Fraction original(*this);

    --(*this);

    return original;
}

Fraction::operator float()
{
    return static_cast<float>(_num) / static_cast<float>(_den);
}
Fraction::operator int()
{
    return _num / _den;
}

std::istream &operator>>(std::istream &input, Fraction &value)
{
    int num = 0;
    int den = 1;
    char slash = '\0';

    input >> num;

    if (input.peek() == '/')
    {
        input >> slash >> den;
    }
    else
    {
        input >> den;
    }

    if (den == 0)
    {
        throw std::invalid_argument("Denominator cannot be zero.");
    }

    value = Fraction(num, den);
    return input;
}

std::ostream &operator<<(std::ostream &output, const Fraction &value)
{
    if (value._den == 1)
    {
        output << value._num;
    }
    else
    {
        output << value._num << "/" << value._den;
    }
    return output;
}
