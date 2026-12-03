#include "Line.h"

Line::Line() : _start(new Point()), _end(new Point())
{
    ++InstanceCount;
}

Line::Line(const Point &start, const Point &end) : _start(new Point(start)), _end(new Point(end))
{
    ++InstanceCount;
}

Line::Line(const Line &other) : Line(*other._start, *other._end) {}

Line::~Line()
{
    if (_start && _end)
        --InstanceCount;

    if (_start)
    {
        delete _start;
        _start = nullptr;
    }

    if (_end)
    {
        delete _end;
        _end = nullptr;
    }
}

float Line::Length() const
{
    if (_start && _end)
    {
        return Point::CalcDistance(_start, _end);
    }
    return 0.0f;
}

std::string Line::ToString() const
{
    std::ostringstream oss;
    oss << "Start: (" << _start->getX() << ',' << _start->getY() << ") \n";
    oss << "End: (" << _end->getX() << ',' << _end->getY() << ") \n";
    oss << "Length: " << this->Length() << '\n';

    return oss.str();
}

Line *Line::Parse(std::string line)
{
    std::vector<std::string> tokens = Tokenizer::Parse(line, "), ");
    if (tokens.size() != 2)
    {
        throw std::invalid_argument("Invalid line format.");
    }

    Point *start = nullptr;
    Point *end = nullptr;
    try
    {
        start = Point::Parse(tokens[0]);
        end = Point::Parse(tokens[1]);

        Line *res = new Line(*start, *end);
        delete start;
        delete end;
        return res;
    }
    catch (...)
    {
        delete start;
        delete end;
        throw;
    }
}

std::istream &operator>>(std::istream &inp, Line &line)
{
    Point start, end;

    if (inp >> start >> end)
    {
        if (Point::CalcDistance(&start, &end) <= 1e-9)
        {
            inp.setstate(std::ios::failbit);
            return inp;
        }

        line.setStart(start);
        line.setEnd(end);
    }
    else
    {
        inp.setstate(std::ios::failbit);
    }

    return inp;
}

std::ostream &operator<<(std::ostream &out, const Line &line)
{
    out << line.ToString();
    return out;
}
