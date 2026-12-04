#include "sequence_initialization.h"
#include <iostream>

int main()
{
    int count;
    std::cout << "Enter N: ";
    if (!(std::cin >> count))
    {
        std::cerr << "Invalid input.\n";
        return 1;
    }

    try
    {
        std::vector<int> values = initializeEvenIndexAndRandom(count);
        std::vector<int> primes = initializeFirstPrimes(count);

        std::cout << "Even-index and random values: ";
        for (int value : values)
            std::cout << value << ' ';

        std::cout << "\nFirst N primes: ";
        for (int value : primes)
            std::cout << value << ' ';
        std::cout << '\n';
    }
    catch (const std::exception &error)
    {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
