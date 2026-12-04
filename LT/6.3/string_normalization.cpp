#include "string_normalization.h"
#include <algorithm>
#include <cctype>

std::string normalizeString(const std::string &value)
{
    std::string result(value);
    std::string::iterator newEnd = std::unique(result.begin(), result.end(), [](char left, char right) {
        unsigned char first = static_cast<unsigned char>(left);
        unsigned char second = static_cast<unsigned char>(right);
        return (std::isspace(first) && std::isspace(second)) ||
               (std::ispunct(first) && std::ispunct(second));
    });
    result.erase(newEnd, result.end());

    std::string::iterator first = std::find_if_not(result.begin(), result.end(), [](char character) {
        return std::isspace(static_cast<unsigned char>(character));
    });
    std::string::reverse_iterator last = std::find_if_not(result.rbegin(), result.rend(), [](char character) {
        return std::isspace(static_cast<unsigned char>(character));
    });
    if (first == result.end())
    {
        return std::string();
    }
    result = std::string(first, last.base());

    bool capitalizeNext = true;
    std::transform(result.begin(), result.end(), result.begin(), [&capitalizeNext](char character) {
        unsigned char current = static_cast<unsigned char>(character);
        if (std::isspace(current) || std::ispunct(current))
        {
            capitalizeNext = true;
            return character;
        }

        if (capitalizeNext && std::isalpha(current))
        {
            character = static_cast<char>(std::toupper(current));
        }
        capitalizeNext = false;
        return character;
    });

    return result;
}
