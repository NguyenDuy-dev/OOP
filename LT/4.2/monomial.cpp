#include "monomial.h"

Monomial::Monomial() : _coeff(0.0), _exp(0) {}
Monomial::Monomial(double coeff, int exp) : _coeff(coeff), _exp(exp) {}
Monomial::Monomial(const Monomial &other) : Monomial(other._coeff, other._exp) {}

Monomial Monomial::operator+(const Monomial &other)
{
    if (_exp != other._exp)
    {
        throw std::invalid_argument("Monomials must have the same exponent to add.");
    }

    return Monomial(_coeff + other._coeff, _exp);
}

Monomial Monomial::operator*(const Monomial &other)
{
    return Monomial(_coeff * other._coeff, _exp + other._exp);
}

Monomial Monomial::operator-(const Monomial &other)
{
    if (_exp != other._exp)
    {
        throw std::invalid_argument("Monomials must have the same exponent to add.");
    }

    return Monomial(_coeff - other._coeff, _exp);
}

bool Monomial::operator>(const Monomial &other)
{
    if (_exp == other._exp)
    {
        return _coeff > other._coeff;
    }

    return _exp > other._exp;
}

bool Monomial::operator<(const Monomial &other)
{
    if (_exp == other._exp)
    {
        return _coeff < other._coeff;
    }

    return _exp < other._exp;
}

bool Monomial::operator==(const Monomial &other)
{
    return (_exp == other._exp && _coeff == other._coeff);
}

bool Monomial::operator!=(const Monomial &other)
{
    return !(*this == other);
}

bool Monomial::operator<=(const Monomial &other)
{
    return !(*this > other);
}

bool Monomial::operator>=(const Monomial &other)
{
    return !(*this < other);
}

Monomial &Monomial::operator=(const Monomial &other)
{
    if (this != &other)
    {
        _exp = other._exp;
        _coeff = other._coeff;
    }

    return *this;
}

Monomial &Monomial::operator+=(const Monomial &other)
{
    if (_exp != other._exp)
    {
        throw std::invalid_argument("Monomials must have the same exponent to add.");
    }

    *this = *this + other;

    return *this;
}

Monomial &Monomial::operator*=(const Monomial &other)
{
    *this = *this * other;

    return *this;
}

Monomial &Monomial::operator-=(const Monomial &other)
{
    if (_exp != other._exp)
    {
        throw std::invalid_argument("Monomials must have the same exponent to subtract.");
    }

    *this = *this - other;

    return *this;
}

Monomial &Monomial::operator++()
{
    ++_exp;
    return *this;
}

Monomial Monomial::operator++(int)
{
    Monomial original(*this);
    ++(*this);
    return original;
}

Monomial &Monomial::operator--()
{
    --_exp;
    return *this;
}

Monomial Monomial::operator--(int)
{
    Monomial original(*this);
    --(*this);
    return original;
}

Monomial Monomial::operator!()
{
    if (_exp == 0)
    {
        return Monomial(0.0, 0);
    }

    return Monomial(_coeff * _exp, _exp - 1);
}

std::istream &operator>>(std::istream &input, Monomial &value)
{
    double coeff = 0.0;
    int exp = 0;

    input >> coeff >> exp;
    if (!input)
    {
        return input;
    }

    value = Monomial(coeff, exp);
    return input;
}
std::ostream &operator<<(std::ostream &output, const Monomial &value)
{
    if (value._coeff == 0)
    {
        return output << "0";
    }

    if (value._exp == 0)
    {
        return output << value._coeff;
    }

    if (value._exp == 1)
    {
        if (value._coeff == 1)
        {
            return output << "x";
        }
        if (value._coeff == -1)
        {
            return output << "-x";
        }
        return output << value._coeff << "x";
    }

    if (value._coeff == 1)
    {
        return output << "x^" << value._exp;
    }
    if (value._coeff == -1)
    {
        return output << "-x^" << value._exp;
    }

    return output << value._coeff << "x^" << value._exp;
}