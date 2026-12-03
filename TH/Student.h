#pragma once
#include <iostream>
#include <stdexcept>
#include <string>
#include <sstream>
#include "Tokenizer.h"

class Student
{
private:
    std::string _id, _name;
    float _math, _literature;

    static void validateScore(float score);

public:
    static int InstanceCount;

    std::string getId() const
    {
        return _id;
    }

    std::string getName() const
    {
        return _name;
    }

    float getMath() const
    {
        return _math;
    }

    float getLiterature() const
    {
        return _literature;
    }

    void setId(const std::string &id)
    {
        _id = id;
    }

    void setName(const std::string &name)
    {
        _name = name;
    }

    void setMath(float math)
    {
        validateScore(math);
        _math = math;
    }

    void setLiterature(float literature)
    {
        validateScore(literature);
        _literature = literature;
    }

    Student();
    Student(const std::string &id, const std::string &name, float math, float literature);
    Student(const Student &other);
    ~Student();

    float CalcGPA() const;
    std::string Rank() const;
    std::string ToString() const;
    static Student *Parse(std::string line);

    friend std::istream &operator>>(std::istream &inp, Student &st);
    friend std::ostream &operator<<(std::ostream &out, const Student &st);
};
