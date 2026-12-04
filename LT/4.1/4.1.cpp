#include "fraction.h"

int main()
{
    int choice;

    do
    {
        std::cout << "\n=== Fraction Menu ===\n"
                  << "1. Test arithmetic\n"
                  << "2. Test comparisons\n"
                  << "3. Test assignment\n"
                  << "4. Test increment and decrement\n"
                  << "5. Test conversions\n"
                  << "0. Exit\n"
                  << "Choose an option: ";
        std::cin >> choice;

        if (choice == 0)
        {
            std::cout << "Goodbye!\n";
            break;
        }

        try
        {
            Fraction a;
            Fraction b;

            switch (choice)
            {
            case 1:
            case 2:
            case 3:
                std::cout << "Enter the first fraction: ";
                std::cin >> a;
                std::cout << "Enter the second fraction: ";
                std::cin >> b;
                break;
            case 4:
            case 5:
                std::cout << "Enter a fraction: ";
                std::cin >> a;
                break;
            default:
                std::cout << "Invalid option. Try again.\n";
                continue;
            }

            switch (choice)
            {
            case 1:
                std::cout << a << " + " << b << " = " << a + b << '\n';
                std::cout << a << " - " << b << " = " << a - b << '\n';
                std::cout << a << " * " << b << " = " << a * b << '\n';
                break;
            case 2:
                std::cout << std::boolalpha;
                std::cout << a << " == " << b << ": " << (a == b) << '\n';
                std::cout << a << " > " << b << ": " << (a > b) << '\n';
                std::cout << a << " < " << b << ": " << (a < b) << '\n';
                std::cout << std::noboolalpha;
                break;
            case 3:
                a += b;
                std::cout << "a += b: " << a << '\n';
                a *= b;
                std::cout << "a *= b: " << a << '\n';
                break;
            case 4:
                std::cout << "a: " << a << '\n';
                std::cout << "++a: " << ++a << '\n';
                std::cout << "a++: " << a++ << '\n';
                std::cout << "a after a++: " << a << '\n';
                std::cout << "--a: " << --a << '\n';
                std::cout << "a--: " << a-- << '\n';
                std::cout << "a after a--: " << a << '\n';
                break;
            case 5:
                std::cout << a << " as float: " << static_cast<float>(a) << '\n';
                std::cout << a << " as int: " << static_cast<int>(a) << '\n';
                break;
            }
        }
        catch (const std::invalid_argument &error)
        {
            std::cout << "Invalid fraction: " << error.what() << '\n';
        }
    } while (choice != 0);

    return 0;
}
