#include "Fraction.h"

int Fraction::Gcd(int a, int b)
{
    a = std::abs(a);
    b = std::abs(b);
    while (b != 0)
    {
        int r = a % b;
        a = b;
        b = r;
    }
    return a == 0 ? 1 : a;
}

void Fraction::normalize()
{
    if (_den < 0)
    {
        _num = -_num;
        _den = -_den;
    }

    int g = Gcd(_num, _den);
    _num /= g;
    _den /= g;
}

Fraction::Fraction() : _num(0), _den(1)
{
    ++InstanceCount;
}

Fraction::Fraction(int num, int den) : _num(num), _den(den)
{
    if (_den == 0)
    {
        throw std::invalid_argument("Denominator cannot be zero.");
    }
    normalize();
    ++InstanceCount;
}

Fraction::Fraction(const Fraction &other) : Fraction(other._num, other._den) {}

Fraction::~Fraction()
{
    --InstanceCount;
}

float Fraction::Value() const
{
    return static_cast<float>(_num) / _den;
}

std::string Fraction::ToString() const
{
    std::ostringstream oss;
    oss << _num << '/' << _den;
    return oss.str();
}

Fraction *Fraction::Parse(std::string line)
{
    std::vector<std::string> tokens = Tokenizer::Parse(line, "/");
    if (tokens.size() != 2)
    {
        throw std::invalid_argument("Invalid fraction format.");
    }

    int num = std::stoi(tokens[0]);
    int den = std::stoi(tokens[1]);

    return new Fraction(num, den);
}

std::istream &operator>>(std::istream &inp, Fraction &frac)
{
    int num, den;
    if (inp >> num >> den)
    {
        if (den == 0)
        {
            inp.setstate(std::ios::failbit);
            return inp;
        }
        frac._num = num;
        frac._den = den;
        frac.normalize();
    }
    else
    {
        inp.setstate(std::ios::failbit);
    }

    return inp;
}

std::ostream &operator<<(std::ostream &out, const Fraction &frac)
{
    out << frac.ToString();
    return out;
}
