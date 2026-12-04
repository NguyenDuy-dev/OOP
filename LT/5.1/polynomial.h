#pragma once
#include <iostream>
#include <stdexcept>

class Polynomial
{
private:
    int _degree;
    double *_coef;
    void normalize();

public:
    int getDegree() const;
    void setDegree(const int degree);
    double getCoef(const int degree) const;
    void setCoef(const int degree, const double value);

public:
    Polynomial();
    Polynomial(const int degree, const double *coef);
    Polynomial(const Polynomial &other);
    ~Polynomial();

public:
    Polynomial operator+(const Polynomial &other) const;
    Polynomial operator-(const Polynomial &other) const;
    Polynomial operator*(const Polynomial &other) const;

    Polynomial &operator=(const Polynomial &other);
    Polynomial &operator+=(const Polynomial &other);
    Polynomial &operator-=(const Polynomial &other);
    Polynomial &operator*=(const Polynomial &other);

    bool operator>(const Polynomial &other) const;
    bool operator<(const Polynomial &other) const;
    bool operator==(const Polynomial &other) const;
    bool operator>=(const Polynomial &other) const;
    bool operator<=(const Polynomial &other) const;
    bool operator!=(const Polynomial &other) const;

    Polynomial operator!() const;
    Polynomial operator~() const;

    double evaluate(double x) const;
    double operator()(double x) const;

    friend std::istream &operator>>(std::istream &input, Polynomial &value);
    friend std::ostream &operator<<(std::ostream &output, const Polynomial &value);
};