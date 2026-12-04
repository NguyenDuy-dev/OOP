#include "palindrome.h"
#include <iostream>
#include <string>

int main()
{
    std::string value;
    std::cout << "Enter a string: ";
    std::getline(std::cin, value);

    std::cout << (isPalindrome(value) ? "Palindrome\n" : "Not a palindrome\n");
    return 0;
}
