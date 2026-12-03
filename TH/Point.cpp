#include "Point.h"

Point::Point() : _x(0), _y(0)
{
    ++InstanceCount;
}

Point::Point(const float &x, const float &y) : _x(x), _y(y)
{
    ++InstanceCount;
}

Point::Point(const Point &other) : Point(other._x, other._y) {}

Point::~Point()
{
    --InstanceCount;
}

float Point::CalcDistanceTo(const Point *other) const
{
    if (!other)
    {
        throw std::invalid_argument("Point cannot be null.");
    }
    float dx = _x - other->_x;
    float dy = _y - other->_y;

    return sqrt(dx * dx + dy * dy);
}

float Point::CalcDistance(const Point *a, const Point *b)
{
    if (!a || !b)
    {
        throw std::invalid_argument("Point cannot be null.");
    }
    return a->CalcDistanceTo(b);
}

std::string Point::ToString() const
{
    std::ostringstream oss;
    oss << '(' << _x << ';' << _y << ')';
    return oss.str();
}

Point *Point::Parse(std::string line)
{
    std::string skipBracket = "";
    for (const char &c : line)
        if (c != '(' && c != ')')
            skipBracket += c;

    std::vector<std::string> tokens = Tokenizer::Parse(skipBracket, ", ");
    if (tokens.size() != 2)
    {
        throw std::invalid_argument("Invalid point format.");
    }

    float tu = std::stof(tokens[0]);
    float mau = std::stof(tokens[1]);

    return new Point(tu, mau);
}

std::istream &operator>>(std::istream &inp, Point &point)
{
    float x, y;
    if (inp >> x >> y)
    {
        point.setX(x);
        point.setY(y);
    }
    else
    {
        inp.setstate(std::ios::failbit);
    }

    return inp;
}

std::ostream &operator<<(std::ostream &out, const Point &point)
{
    out << point.ToString();
    return out;
}
