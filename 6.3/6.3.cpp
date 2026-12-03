#include "string_normalization.h"
#include <iostream>
#include <string>

int main()
{
    std::string value;
    std::cout << "Enter a string: ";
    std::getline(std::cin, value);

    std::cout << normalizeString(value) << '\n';
    return 0;
}
