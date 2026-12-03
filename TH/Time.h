#pragma once
#include <iostream>
#include <stdexcept>
#include <string>
#include <sstream>
#include <iomanip>
#include "Tokenizer.h"

class Time
{
private:
    int _second, _minute, _hour;

public:
    static int InstanceCount;

    int getSecond() const
    {
        return _second;
    }

    int getMinute() const
    {
        return _minute;
    }

    int getHour() const
    {
        return _hour;
    }

    void setSecond(int second)
    {
        if (second < 0 || second > 59)
            return;
        _second = second;
    }

    void setMinute(int minute)
    {
        if (minute < 0 || minute > 59)
            return;
        _minute = minute;
    }

    void setHour(int hour)
    {
        if (hour < 0 || hour > 23)
            return;
        _hour = hour;
    }

    Time();
    Time(const int &second, const int &minute, const int &hour);
    Time(const Time &other);
    ~Time();

    static bool isValid(int second, int minute, int hour);
    std::string ToString() const;
    static Time *Parse(std::string line);

    friend std::istream &operator>>(std::istream &inp, Time &t);
    friend std::ostream &operator<<(std::ostream &out, const Time &t);
};