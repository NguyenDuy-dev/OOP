#include "Time.h"

Time::Time() : _second(0), _minute(0), _hour(0) { ++InstanceCount; }

Time::Time(const int &second, const int &minute, const int &hour) : _second(second), _minute(minute), _hour(hour)
{
    if (!isValid(second, minute, hour))
    {
        throw std::invalid_argument("Invalid time.");
    }
    ++InstanceCount;
}

Time::Time(const Time &other) : Time(other._second, other._minute, other._hour) {}

Time::~Time()
{
    _second = 0;
    _minute = 0;
    _hour = 0;
    --InstanceCount;
}

bool Time::isValid(int second, int minute, int hour)
{
    return (second >= 0 && second <= 59 && minute >= 0 && minute <= 59 && hour >= 0 && hour <= 23);
}

std::string Time::ToString() const
{
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << _hour << ":"
        << std::setw(2) << _minute << ":"
        << std::setw(2) << _second;

    return oss.str();
}

Time *Time::Parse(std::string line)
{
    std::vector<std::string> tokens = Tokenizer::Parse(line, ":");
    if (tokens.size() != 3)
    {
        throw std::invalid_argument("Invalid time format.");
    }

    int hour = std::stoi(tokens[0]);
    int minute = std::stoi(tokens[1]);
    int second = std::stoi(tokens[2]);

    return new Time(second, minute, hour);
}

std::istream &operator>>(std::istream &inp, Time &t)
{
    int second, minute, hour;

    if (inp >> hour >> minute >> second)
    {
        if (!Time::isValid(second, minute, hour))
        {
            inp.setstate(std::ios::failbit);
            return inp;
        }

        t.setSecond(second);
        t.setMinute(minute);
        t.setHour(hour);
    }
    else
    {
        inp.setstate(std::ios::failbit);
    }

    return inp;
}

std::ostream &operator<<(std::ostream &out, const Time &t)
{
    out << t.ToString();
    return out;
}