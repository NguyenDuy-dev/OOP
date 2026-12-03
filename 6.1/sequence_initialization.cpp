#include "sequence_initialization.h"
#include <algorithm>
#include <iterator>
#include <numeric>
#include <random>
#include <stdexcept>

std::vector<int> initializeEvenIndexAndRandom(const int count)
{
    if (count < 0)
    {
        throw std::invalid_argument("The number of elements must be non-negative.");
    }

    std::vector<int> values(count);
    std::random_device seed;
    std::mt19937 generator(seed());
    std::uniform_int_distribution<int> distribution(0, 100);
    std::generate(values.begin(), values.end(), [&generator, &distribution]() {
        return distribution(generator);
    });

    std::vector<int> evenIndexValues((count + 1) / 2);
    std::iota(evenIndexValues.begin(), evenIndexValues.end(), 1);
    std::vector<int>::const_iterator value = evenIndexValues.begin();
    for (int i = 0; i < count; i += 2)
    {
        values[i] = *value;
        ++value;
    }

    return values;
}

std::vector<int> initializeFirstPrimes(const int count)
{
    if (count < 0)
    {
        throw std::invalid_argument("The number of primes must be non-negative.");
    }

    std::vector<int> primes;
    int candidate = 2;

    std::generate_n(std::back_inserter(primes), count, [&candidate]() {
        while (true)
        {
            bool isPrime = true;
            for (int divisor = 2; divisor <= candidate / divisor; ++divisor)
            {
                if (candidate % divisor == 0)
                {
                    isPrime = false;
                    break;
                }
            }

            if (isPrime)
            {
                return candidate++;
            }
            ++candidate;
        }
    });

    return primes;
}
