#include "prime_filter.h"
#include <exception>
#include <iostream>

int main()
{
    try
    {
        filterNonPrimeNumbers("INPUT.TXT", "OUTPUT.TXT");
        std::cout << "Non-prime numbers were written to OUTPUT.TXT.\n";
    }
    catch (const std::exception &error)
    {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
