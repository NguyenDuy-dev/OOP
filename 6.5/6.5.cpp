#include "gpa_frequency.h"
#include <iostream>
#include <vector>

int main()
{
    const std::vector<Student> students = {
        {"John", 7},
        {"Eve", 9},
        {"Ander", 7},
        {"Dora", 8},
        {"Tom", 7},
        {"Alex", 9}};

    printGpaCounts(students, std::cout);
    return 0;
}
