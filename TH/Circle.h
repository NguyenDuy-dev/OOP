#include "Point.h"

class Circle
{
private:
    Point *_center;
    float _radius;

public:
    static int InstanceCount;
    const float PI = 3.14;

    float getRadius() const
    {
        return _radius;
    }

    Point getCenter() const
    {
        return *_center;
    }

    void setRadius(const float &rad)
    {
        if (rad < 0.0f)
        {
            throw std::invalid_argument("Radius cannot be negative.");
        }
        _radius = rad;
    }

    void setCenter(const Point &center)
    {
        if (_center)
        {
            delete _center;
            _center = nullptr;
        }

        _center = new Point(center);
    }

    Circle();
    Circle(const Point &center, const float &rad);
    Circle(const Circle &other);
    ~Circle();

    float Diameter() const;
    float Perimeter() const;
    float Area() const;

    std::string ToString() const;
    static Circle *Parse(std::string line);

    friend std::istream &operator>>(std::istream &inp, Circle &circle);
    friend std::ostream &operator<<(std::ostream &out, const Circle &circle);
};
