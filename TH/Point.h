#pragma once
#include <iostream>
#include <stdexcept>
#include <string>
#include <sstream>
#include <cmath>
#include "Tokenizer.h"

class Point
{
private:
    float _x, _y;

public:
    static int InstanceCount;

    float getX() const
    {
        return _x;
    }

    float getY() const
    {
        return _y;
    }

    void setX(float x)
    {
        _x = x;
    }

    void setY(float y)
    {
        _y = y;
    }

    Point();
    Point(const float &x, const float &y);
    Point(const Point &other);
    ~Point();

    float CalcDistanceTo(const Point *other) const;
    static float CalcDistance(const Point *a, const Point *b);

    std::string ToString() const;
    static Point *Parse(std::string line);

    friend std::istream &operator>>(std::istream &inp, Point &point);
    friend std::ostream &operator<<(std::ostream &out, const Point &point);
};