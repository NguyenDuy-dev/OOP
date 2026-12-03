#include "Point.h"

class Rectangle
{
private:
    Point *_topLeft, *_botRight;

public:
    static int InstanceCount;

    Point getTopLeft() const
    {
        if (!_topLeft)
            return Point();
        return *_topLeft;
    }

    Point getBotRight() const
    {
        if (!_botRight)
            return Point();
        return *_botRight;
    }

    void setTopLeft(const Point &topLeft)
    {
        if (_topLeft)
        {
            delete _topLeft;
            _topLeft = nullptr;
        }

        _topLeft = new Point(topLeft);
    }

    void setBotRight(const Point &botRight)
    {
        if (_botRight)
        {
            delete _botRight;
            _botRight = nullptr;
        }

        _botRight = new Point(botRight);
    }

    Rectangle();
    Rectangle(const Point &topLeft, const Point &botRight);
    Rectangle(const Rectangle &other);
    ~Rectangle();

    float Perimeter() const;
    float Area() const;

    std::string ToString() const;
    static Rectangle *Parse(std::string line);

    friend std::istream &operator>>(std::istream &inp, Rectangle &rec);
    friend std::ostream &operator<<(std::ostream &out, const Rectangle &rec);
};
