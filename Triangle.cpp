#include "Triangle.h"

Triangle::Triangle() : _A(new Point()), _B(new Point()), _C(new Point()) { ++InstanceCount; }

Triangle::Triangle(const Point &a, const Point &b, const Point &c) : _A(new Point(a)), _B(new Point(b)), _C(new Point(c)) { ++InstanceCount; }

Triangle::Triangle(const Triangle &other) : Triangle(*other._A, *other._B, *other._C) {}

Triangle::~Triangle()
{
    if (_A && _B && _C)
        --InstanceCount;

    if (_A)
    {
        delete _A;
        _A = nullptr;
    }

    if (_B)
    {
        delete _B;
        _B = nullptr;
    }

    if (_C)
    {
        delete _C;
        _C = nullptr;
    }
}

float Triangle::Perimeter() const
{
    float AB = Point::CalcDistance(_A, _B);
    float AC = Point::CalcDistance(_A, _C);
    float BC = Point::CalcDistance(_B, _C);

    return AB + AC + BC;
}

float Triangle::Area() const
{
    float AB = Point::CalcDistance(_A, _B);
    float AC = Point::CalcDistance(_A, _C);
    float BC = Point::CalcDistance(_B, _C);
    float p = (AB + AC + BC) / 2.0;

    return sqrt(p * (p - AB) * (p - AC) * (p - BC));
}

std::string Triangle::ToString() const
{
    std::ostringstream oss;
    oss << _A->ToString() << ", " << _B->ToString() << ", " << _C->ToString();
    return oss.str();
}

Triangle *Triangle::Parse(std::string line)
{
    std::vector<std::string> tokens = Tokenizer::Parse(line, "), ");
    if (tokens.size() != 3)
    {
        throw std::invalid_argument("Invalid triangle format.");
    }

    Point *A = nullptr;
    Point *B = nullptr;
    Point *C = nullptr;
    try
    {
        A = Point::Parse(tokens[0]);
        B = Point::Parse(tokens[1]);
        C = Point::Parse(tokens[2]);

        Triangle *res = new Triangle(*A, *B, *C);
        delete A;
        delete B;
        delete C;
        return res;
    }
    catch (...)
    {
        delete A;
        delete B;
        delete C;
        throw;
    }
}

std::istream &operator>>(std::istream &inp, Triangle &t)
{
    Point A, B, C;

    if (inp >> A >> B >> C)
    {
        float AB = Point::CalcDistance(&A, &B);
        float AC = Point::CalcDistance(&A, &C);
        float BC = Point::CalcDistance(&B, &C);

        if (AB + AC <= BC || AB + BC <= AC || AC + BC <= AB)
        {
            inp.setstate(std::ios::failbit);
            return inp;
        }

        t.setA(&A);
        t.setB(&B);
        t.setC(&C);
    }
    else
    {
        inp.setstate(std::ios::failbit);
    }

    return inp;
}

std::ostream &operator<<(std::ostream &out, const Triangle &t)
{
    out << t.ToString();
    return out;
}