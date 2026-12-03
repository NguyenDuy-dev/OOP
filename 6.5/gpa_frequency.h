#pragma once
#include <iosfwd>
#include <string>
#include <vector>

struct Student
{
    std::string name;
    double gpa;
};

void printGpaCounts(const std::vector<Student> &students, std::ostream &output);
