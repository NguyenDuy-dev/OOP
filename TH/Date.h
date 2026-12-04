#pragma once
#include <iostream>
#include <stdexcept>
#include <string>
#include <sstream>
#include <iomanip>

class Date
{
private:
    int _day, _month, _year;

public:
    static int InstanceCount;

    int getDay() const
    {
        return _day;
    }

    int getMonth() const
    {
        return _month;
    }

    int getYear() const
    {
        return _year;
    }

    void setDay(int day)
    {
        _day = day;
    }

    void setMonth(int month)
    {
        _month = month;
    }

    void setYear(int year)
    {
        _year = year;
    }

    Date();
    Date(int day, int month, int year);
    Date(const Date &other);
    ~Date();

    static bool IsLeapYear(int year);
    static int DaysInMonth(int month, int year);
    bool IsValid() const;
    std::string ToString() const;

    static Date *Parse(std::string info);
    friend std::istream &operator>>(std::istream &in, Date &d);
    friend std::ostream &operator<<(std::ostream &out, const Date &d);
};