#include "palindrome.h"
#include <algorithm>
#include <cctype>

bool isPalindrome(const std::string &value)
{
    std::string normalized(value);
    normalized.erase(std::remove_if(normalized.begin(), normalized.end(), [](char character) {
        return !std::isalnum(static_cast<unsigned char>(character));
    }), normalized.end());

    std::transform(normalized.begin(), normalized.end(), normalized.begin(), [](char character) {
        return static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
    });

    return std::equal(normalized.begin(), normalized.begin() + normalized.size() / 2, normalized.rbegin());
}
