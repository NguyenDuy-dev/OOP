#pragma once
#include "Point.h"

class Triangle
{
private:
    Point *_A, *_B, *_C;

public:
    static int InstanceCount;

    Point getA() const
    {
        if (!_A)
            return Point();
        return *_A;
    }

    Point getB() const
    {
        if (!_B)
            return Point();
        return *_B;
    }

    Point getC() const
    {
        if (!_C)
            return Point();
        return *_C;
    }

    void setA(const Point *A)
    {
        if (!A)
            throw std::invalid_argument("Point cannot be null.");
        if (_A)
        {
            delete _A;
            _A = nullptr;
        }

        _A = new Point(*A);
    }

    void setB(const Point *B)
    {
        if (!B)
            throw std::invalid_argument("Point cannot be null.");
        if (_B)
        {
            delete _B;
            _B = nullptr;
        }

        _B = new Point(*B);
    }

    void setC(const Point *C)
    {
        if (!C)
            throw std::invalid_argument("Point cannot be null.");
        if (_C)
        {
            delete _C;
            _C = nullptr;
        }

        _C = new Point(*C);
    }

    Triangle();
    Triangle(const Point &a, const Point &b, const Point &c);
    Triangle(const Triangle &other);
    ~Triangle();

    float Perimeter() const;
    float Area() const;
    std::string ToString() const;
    static Triangle *Parse(std::string line);

    friend std::istream &operator>>(std::istream &inp, Triangle &t);
    friend std::ostream &operator<<(std::ostream &out, const Triangle &t);
};