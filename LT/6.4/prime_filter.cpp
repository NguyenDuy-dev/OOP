#include "prime_filter.h"
#include <algorithm>
#include <fstream>
#include <iterator>
#include <stdexcept>

namespace
{
bool isPrime(const int value)
{
    if (value < 2)
    {
        return false;
    }

    for (int divisor = 2; divisor <= value / divisor; ++divisor)
    {
        if (value % divisor == 0)
        {
            return false;
        }
    }

    return true;
}
}

void filterNonPrimeNumbers(const std::string &inputFile, const std::string &outputFile)
{
    std::ifstream input(inputFile);
    if (!input)
    {
        throw std::runtime_error("Could not open input file: " + inputFile);
    }

    std::ofstream output(outputFile);
    if (!output)
    {
        throw std::runtime_error("Could not open output file: " + outputFile);
    }

    std::remove_copy_if(std::istream_iterator<int>(input), std::istream_iterator<int>(),
                        std::ostream_iterator<int>(output, "\n"), isPrime);
    if (!input.eof())
    {
        throw std::runtime_error("Input file contains an invalid integer.");
    }
    if (!output)
    {
        throw std::runtime_error("Could not write to output file: " + outputFile);
    }
}
