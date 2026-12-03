#include "Point.h"

class Line
{
private:
    Point *_start, *_end;

public:
    static int InstanceCount;

    Point getStart() const
    {
        if (!_start)
            return {0, 0};
        return *_start;
    }

    Point getEnd() const
    {
        if (!_end)
            return {0, 0};
        return *_end;
    }

    void setStart(const Point &start)
    {
        if (_start)
        {
            delete _start;
            _start = nullptr;
        }

        _start = new Point(start);
    }

    void setEnd(const Point &end)
    {
        if (_end)
        {
            delete _end;
            _end = nullptr;
        }

        _end = new Point(end);
    }

    Line();
    Line(const Point &start, const Point &end);
    Line(const Line &other);
    ~Line();

    float Length() const;
    std::string ToString() const;
    static Line* Parse(std::string line);

    friend std::istream &operator>>(std::istream &inp, Line &line);
    friend std::ostream &operator<<(std::ostream &out, const Line &line);
};
