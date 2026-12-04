#include "Date.h"
#include "Tokenizer.h"

Date::Date() : _day(1), _month(1), _year(2000)
{
    InstanceCount++;
}

Date::Date(int day, int month, int year) : _day(day), _month(month), _year(year)
{
    if (!IsValid())
    {
        throw std::invalid_argument("Invalid date.");
    }
    InstanceCount++;
}

Date::Date(const Date &other) : _day(other._day), _month(other._month), _year(other._year)
{
    InstanceCount++;
}

Date::~Date()
{
    --InstanceCount;
}

bool Date::IsLeapYear(int year)
{
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

int Date::DaysInMonth(int month, int year)
{
    switch (month)
    {
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
    case 10:
    case 12:
        return 31;
    case 4:
    case 6:
    case 9:
    case 11:
        return 30;
    case 2:
        return IsLeapYear(year) ? 29 : 28;
    default:
        return 0;
    }
}

bool Date::IsValid() const
{
    return (_year >= 1 && _month >= 1 && _month <= 12 && _day >= 1 && _day <= DaysInMonth(_month, _year));
}

std::string Date::ToString() const
{
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << _day << "/"
        << std::setw(2) << _month << "/"
        << std::setw(4) << _year;
    return oss.str();
}

Date *Date::Parse(std::string info)
{
    std::vector<std::string> tokens = Tokenizer::Parse(info, "/");
    if (tokens.size() != 3)
    {
        throw std::invalid_argument("Invalid date format.");
    }
    return new Date(std::stoi(tokens[0]), std::stoi(tokens[1]), std::stoi(tokens[2]));
}

std::istream &operator>>(std::istream &inp, Date &d)
{
    int day, month, year;

    if (inp >> day && inp.ignore(1) && inp >> month && inp.ignore(1) && inp >> year)
    {
        if (day < 1 || month < 1 || month > 12 || year < 1 || day > Date::DaysInMonth(month, year))
        {
            inp.setstate(std::ios::failbit);
            return inp;
        }

        d.setDay(day);
        d.setMonth(month);
        d.setYear(year);
    }
    else
    {
        inp.setstate(std::ios::failbit);
    }
    return inp;
}

std::ostream &operator<<(std::ostream &out, const Date &d)
{
    out << d.ToString();
    return out;
}