#include "polynomial.h"

const double eps = 1e-9;
const int MAX_DEG = 1e6;

void Polynomial::normalize()
{
    while (_degree > 0 && std::abs(_coef[_degree]) < eps)
    {
        --_degree;
    }
}

int Polynomial::getDegree() const
{
    return _degree;
}

void Polynomial::setDegree(const int degree)
{
    if (degree < 0)
    {
        throw std::invalid_argument("Degree must be non-negative.");
    }

    if (degree > MAX_DEG)
    {
        throw std::invalid_argument("Degree must be lower than 10^6.");
    }

    double *newCoef = new double[degree + 1]{0.0};
    int minDeg = std::min(_degree, degree);

    for (int i = 0; i <= minDeg; ++i)
    {
        newCoef[i] = _coef[i];
    }

    delete[] _coef;
    _degree = degree;
    _coef = newCoef;
}

double Polynomial::getCoef(const int degree) const
{
    if (degree < 0)
    {
        throw std::invalid_argument("Degree must be non-negative.");
    }

    if (degree > _degree)
    {
        throw std::invalid_argument("Degree must be lower than current degree.");
    }

    return _coef[degree];
}

void Polynomial::setCoef(const int degree, const double value)
{
    if (degree < 0)
    {
        throw std::invalid_argument("Degree must be non-negative.");
    }

    if (degree > MAX_DEG)
    {
        throw std::invalid_argument("Degree must be lower than 10^6.");
    }

    if (degree > _degree)
    {
        double *newCoef = new double[degree + 1]{0.0};

        for (int i = 0; i <= _degree; ++i)
        {
            newCoef[i] = _coef[i];
        }

        newCoef[degree] = value;

        delete[] _coef;
        _degree = degree;
        _coef = newCoef;
    }
    else
    {
        _coef[degree] = value;
    }

    normalize();
}

Polynomial::Polynomial() : _degree(0), _coef(new double[1]{0.0}) {};

Polynomial::Polynomial(const int degree, const double *coef) : _degree(degree), _coef(nullptr)
{
    if (degree < 0)
    {
        throw std::invalid_argument("Degree must be non-negative.");
    }

    if (degree > MAX_DEG)
    {
        throw std::invalid_argument("Degree must be lower than 10^6.");
    }

    _coef = new double[_degree + 1]{0.0};

    if (coef != nullptr)
    {
        for (int i = 0; i <= _degree; ++i)
        {
            _coef[i] = coef[i];
        }
    }

    normalize();
}

Polynomial::Polynomial(const Polynomial &other) : Polynomial(other._degree, other._coef) {}

Polynomial::~Polynomial()
{
    delete[] _coef;
    _coef = nullptr;
    _degree = 0;
}

Polynomial Polynomial::operator+(const Polynomial &other) const
{
    int maxDeg = std::max(_degree, other._degree);
    double *newCoef = new double[maxDeg + 1]{0.0};

    double t1, t2;
    for (int i = 0; i <= maxDeg; ++i)
    {
        t1 = (_degree >= i) ? _coef[i] : 0.0;
        t2 = (other._degree >= i) ? other._coef[i] : 0.0;

        newCoef[i] = t1 + t2;
    }

    Polynomial res(maxDeg, newCoef);
    delete[] newCoef;
    return res;
}

Polynomial Polynomial::operator-(const Polynomial &other) const
{
    int maxDeg = std::max(_degree, other._degree);
    double *newCoef = new double[maxDeg + 1]{0.0};

    double t1, t2;
    for (int i = 0; i <= maxDeg; ++i)
    {
        t1 = (_degree >= i) ? _coef[i] : 0.0;
        t2 = (other._degree >= i) ? other._coef[i] : 0.0;

        newCoef[i] = t1 - t2;
    }

    Polynomial res(maxDeg, newCoef);
    delete[] newCoef;
    return res;
}

Polynomial Polynomial::operator*(const Polynomial &other) const
{
    int maxDeg = _degree + other._degree;
    double *newCoef = new double[maxDeg + 1]{0.0};

    for (int i = 0; i <= _degree; ++i)
        for (int j = 0; j <= other._degree; ++j)
        {
            newCoef[i + j] += _coef[i] * other._coef[j];
        }

    Polynomial res(maxDeg, newCoef);
    delete[] newCoef;
    return res;
}

Polynomial &Polynomial::operator=(const Polynomial &other)
{
    if (this != &other)
    {
        delete[] _coef;
        _coef = new double[other._degree + 1]{0.0};
        _degree = other._degree;

        for (int i = 0; i <= _degree; ++i)
            _coef[i] = other._coef[i];
    }

    return *this;
}

Polynomial &Polynomial::operator+=(const Polynomial &other)
{
    return *this = *this + other;
}

Polynomial &Polynomial::operator-=(const Polynomial &other)
{
    return *this = *this - other;
}

Polynomial &Polynomial::operator*=(const Polynomial &other)
{
    return *this = *this * other;
}

bool Polynomial::operator>(const Polynomial &other) const
{
    int maxDeg = std::max(_degree, other._degree);

    for (int i = maxDeg; i >= 0; --i)
    {
        double c1 = (i <= _degree) ? _coef[i] : 0.0;
        double c2 = (i <= other._degree) ? other._coef[i] : 0.0;

        if (c1 - c2 > eps)
        {
            return true;
        }
        if (c2 - c1 > eps)
        {
            return false;
        }
    }

    return false;
}

bool Polynomial::operator<(const Polynomial &other) const
{
    return (other > *this);
}

bool Polynomial::operator==(const Polynomial &other) const
{
    if (_degree != other._degree)
    {
        return false;
    }

    for (int i = _degree; i >= 0; --i)
    {
        if (std::abs(_coef[i] - other._coef[i]) > eps)
        {
            return false;
        }
    }

    return true;
}

bool Polynomial::operator>=(const Polynomial &other) const
{
    return !(*this < other);
}

bool Polynomial::operator<=(const Polynomial &other) const
{
    return !(*this > other);
}

bool Polynomial::operator!=(const Polynomial &other) const
{
    return !(*this == other);
}

Polynomial Polynomial::operator!() const
{
    if (_degree == 0)
    {
        return Polynomial();
    }

    int newDeg = _degree - 1;
    double *newCoef = new double[newDeg + 1]{0.0};

    for (int i = 1; i <= _degree; ++i)
    {
        newCoef[i - 1] = _coef[i] * i;
    }

    Polynomial res(newDeg, newCoef);
    delete[] newCoef;
    return res;
}

Polynomial Polynomial::operator~() const
{
    if (_degree == 0 && std::abs(_coef[0]) < eps)
    {
        return Polynomial();
    }

    int newDeg = _degree + 1;
    double *newCoef = new double[newDeg + 1]{0.0};

    for (int i = 0; i <= _degree; ++i)
    {
        newCoef[i + 1] = _coef[i] / (i + 1.0);
    }

    Polynomial res(newDeg, newCoef);
    delete[] newCoef;
    return res;
}

double Polynomial::evaluate(double x) const
{
    double res = 0.0;

    for (int i = _degree; i >= 0; --i)
    {
        res = res * x + _coef[i];
    }

    return res;
}

double Polynomial::operator()(double x) const
{
    return evaluate(x);
}

std::istream &operator>>(std::istream &input, Polynomial &value)
{
    int deg = 0;
    if (!(input >> deg))
    {
        return input;
    }

    if (deg < 0)
    {
        input.setstate(std::ios::failbit);
        return input;
    }

    double *temp = new double[deg + 1];
    for (int i = deg; i >= 0; --i)
    {
        if (!(input >> temp[i]))
        {
            delete[] temp;
            return input;
        }
    }

    delete[] value._coef;
    value._degree = deg;
    value._coef = temp;
    value.normalize();

    return input;
}

std::ostream &operator<<(std::ostream &output, const Polynomial &value)
{
    bool isZero = true;
    for (int i = 0; i <= value._degree; ++i)
    {
        if (std::abs(value._coef[i]) >= 1e-9)
        {
            isZero = false;
            break;
        }
    }

    if (isZero)
    {
        output << "0";
        return output;
    }

    bool firstTerm = true;
    for (int i = value._degree; i >= 0; --i)
    {
        double c = value._coef[i];
        if (std::abs(c) < 1e-9)
        {
            continue;
        }

        if (firstTerm)
        {
            if (c < 0)
            {
                output << "-";
            }

            double absC = std::abs(c);

            if (i == 0 || std::abs(absC - 1.0) >= 1e-9)
            {
                output << absC;
            }

            if (i > 0)
            {
                output << "x";
                if (i > 1)
                {
                    output << "^" << i;
                }
            }

            firstTerm = false;
        }
        else
        {
            if (c > 0)
            {
                output << " + ";
            }
            else
            {
                output << " - ";
            }

            double absC = std::abs(c);

            if (i == 0 || std::abs(absC - 1.0) >= 1e-9)
            {
                output << absC;
            }

            if (i > 0)
            {
                output << "x";
                if (i > 1)
                {
                    output << "^" << i;
                }
            }
        }
    }

    return output;
}
