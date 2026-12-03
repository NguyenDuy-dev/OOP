#include "Circle.h"

Circle::Circle() : _center(new Point()), _radius(0)
{
    ++InstanceCount;
}

Circle::Circle(const Point &center, const float &rad) : _center(nullptr), _radius(rad)
{
    if (rad < 0.0f)
    {
        throw std::invalid_argument("Radius cannot be negative.");
    }
    _center = new Point(center);
    ++InstanceCount;
}

Circle::Circle(const Circle &other) : Circle(*other._center, other._radius) {}

Circle::~Circle()
{
    if (_center)
    {
        --InstanceCount;
        _radius = 0;
        delete _center;
        _center = nullptr;
    }
}

float Circle::Diameter() const
{
    return _radius * 2.0f;
}

float Circle::Perimeter() const
{
    return 2.0f * PI * _radius;
}

float Circle::Area() const
{
    return PI * _radius * _radius;
}

std::string Circle::ToString() const
{
    std::ostringstream oss;
    oss << "Center: (" << _center->getX() << ',' << _center->getY() << ") \n";
    oss << "Radius: " << _radius << '\n';
    oss << "Diameter: " << this->Diameter() << '\n';
    oss << "Perimeter: " << this->Perimeter() << '\n';
    oss << "Area: " << this->Area() << '\n';

    return oss.str();
}

Circle *Circle::Parse(std::string line)
{
    std::vector<std::string> tokens = Tokenizer::Parse(line, "), ");
    if (tokens.size() != 2)
    {
        throw std::invalid_argument("Invalid circle format.");
    }

    Point *center = nullptr;
    try
    {
        center = Point::Parse(tokens[0]);
        float radius = std::stof(tokens[1]);

        Circle *res = new Circle(*center, radius);
        delete center;
        return res;
    }
    catch (...)
    {
        delete center;
        throw;
    }
}

std::istream &operator>>(std::istream &inp, Circle &circle)
{
    Point center;
    float radius;

    if (inp >> center >> radius)
    {
        if (radius < 1e-9)
        {
            inp.setstate(std::ios::failbit);
            return inp;
        }

        circle.setCenter(center);
        circle.setRadius(radius);
    }
    else
    {
        inp.setstate(std::ios::failbit);
    }

    return inp;
}

std::ostream &operator<<(std::ostream &out, const Circle &circle)
{
    out << circle.ToString();
    return out;
}
