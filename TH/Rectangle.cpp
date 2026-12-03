#include "Rectangle.h"

Rectangle::Rectangle() : _topLeft(new Point()), _botRight(new Point())
{
    ++InstanceCount;
}

Rectangle::Rectangle(const Point &topLeft, const Point &botRight) : _topLeft(new Point(topLeft)), _botRight(new Point(botRight))
{
    ++InstanceCount;
}

Rectangle::Rectangle(const Rectangle &other) : Rectangle(*other._topLeft, *other._botRight) {}

Rectangle::~Rectangle()
{
    if (_topLeft && _botRight)
    {
        --InstanceCount;
    }

    if (_topLeft)
    {
        delete _topLeft;
        _topLeft = nullptr;
    }

    if (_botRight)
    {
        delete _botRight;
        _botRight = nullptr;
    }
}

float Rectangle::Perimeter() const
{
    float dx = fabs(_topLeft->getX() - _botRight->getX());
    float dy = fabs(_topLeft->getY() - _botRight->getY());

    return 2.0 * (dx + dy);
}

float Rectangle::Area() const
{
    float dx = fabs(_topLeft->getX() - _botRight->getX());
    float dy = fabs(_topLeft->getY() - _botRight->getY());

    return dx * dy;
}

std::string Rectangle::ToString() const
{
    std::ostringstream oss;
    oss << "Top Left: (" << _topLeft->getX() << ',' << _topLeft->getY() << ") \n";
    oss << "Bot Right: (" << _botRight->getX() << ',' << _botRight->getY() << ") \n";
    oss << "Perimetre: " << this->Perimeter() << '\n';
    oss << "Area: " << this->Area() << '\n';

    return oss.str();
}

Rectangle *Rectangle::Parse(std::string line)
{
    std::vector<std::string> tokens = Tokenizer::Parse(line, "), ");
    if (tokens.size() != 2)
    {
        throw std::invalid_argument("Invalid rectangle format.");
    }

    Point *topLeft = nullptr;
    Point *botRight = nullptr;
    try
    {
        topLeft = Point::Parse(tokens[0]);
        botRight = Point::Parse(tokens[1]);

        Rectangle *res = new Rectangle(*topLeft, *botRight);
        delete topLeft;
        delete botRight;
        return res;
    }
    catch (...)
    {
        delete topLeft;
        delete botRight;
        throw;
    }
}

std::istream &operator>>(std::istream &inp, Rectangle &rec)
{
    Point topLeft, botRight;

    if (inp >> topLeft >> botRight)
    {
        if (Point::CalcDistance(&topLeft, &botRight) <= 1e-9)
        {
            inp.setstate(std::ios::failbit);
            return inp;
        }

        rec.setTopLeft(topLeft);
        rec.setBotRight(botRight);
    }
    else
    {
        inp.setstate(std::ios::failbit);
    }

    return inp;
}

std::ostream &operator<<(std::ostream &out, const Rectangle &rec)
{
    out << rec.ToString();
    return out;
}
