#include "array.h"

int main()
{
    Array<int> values(5);

    std::cout << "Enter 5 integers: ";
    std::cin >> values;
    std::cout << "Array values: " << values << '\n';

    std::cout << "First element: " << values[0] << '\n';
    values[2] = 99;
    std::cout << "After update: " << values << '\n';

    int *ptr = values;
    std::cout << "Pointer value: " << ptr[3] << '\n';

    Array<int> copy = values;
    std::cout << "Copy: " << copy << '\n';

    return 0;
}
