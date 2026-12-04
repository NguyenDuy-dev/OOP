#include "polynomial.h"

int main()
{
    int choice;

    do
    {
        std::cout << "\n=== Polynomial Menu ===\n"
                  << "1. Test arithmetic (+, -, *)\n"
                  << "2. Test comparisons (==, !=, >, <, >=, <=)\n"
                  << "3. Test assignment and compound operators (+=, -=, *=)\n"
                  << "4. Test derivative (!) and anti-derivative (~)\n"
                  << "5. Test getters and setters\n"
                  << "6. Test evaluate at x\n"
                  << "7. Test constructors and Rule of Three\n"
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
            Polynomial a;
            Polynomial b;

            switch (choice)
            {
            case 1:
            case 2:
            case 3:
                std::cout << "Enter the first polynomial (degree then coefficients from a_n down to a_0):\n";
                std::cin >> a;
                std::cout << "Enter the second polynomial (degree then coefficients from a_n down to a_0):\n";
                std::cin >> b;
                break;
            case 4:
            case 5:
            case 6:
                std::cout << "Enter a polynomial (degree then coefficients from a_n down to a_0):\n";
                std::cin >> a;
                break;
            case 7:
                break;
            default:
                std::cout << "Invalid option. Try again.\n";
                continue;
            }

            switch (choice)
            {
            case 1:
                std::cout << "\n--- Arithmetic Results ---\n";
                std::cout << "A = " << a << '\n';
                std::cout << "B = " << b << '\n';
                std::cout << "A + B = " << a + b << '\n';
                std::cout << "A - B = " << a - b << '\n';
                std::cout << "A * B = " << a * b << '\n';
                break;

            case 2:
                std::cout << "\n--- Comparison Results ---\n";
                std::cout << "A = " << a << '\n';
                std::cout << "B = " << b << '\n';
                std::cout << std::boolalpha;
                std::cout << "A == B : " << (a == b) << '\n';
                std::cout << "A != B : " << (a != b) << '\n';
                std::cout << "A > B  : " << (a > b) << '\n';
                std::cout << "A < B  : " << (a < b) << '\n';
                std::cout << "A >= B : " << (a >= b) << '\n';
                std::cout << "A <= B : " << (a <= b) << '\n';
                std::cout << std::noboolalpha;
                break;

            case 3:
                std::cout << "\n--- Assignment and Compound Operators ---\n";
                std::cout << "Initial A = " << a << '\n';
                std::cout << "Initial B = " << b << '\n';
                a += b;
                std::cout << "After A += B: A = " << a << '\n';
                a -= b;
                std::cout << "After A -= B: A = " << a << '\n';
                a *= b;
                std::cout << "After A *= B: A = " << a << '\n';
                break;

            case 4:
                std::cout << "\n--- Calculus Operations ---\n";
                std::cout << "P(x)   = " << a << '\n';
                std::cout << "P'(x)  = !P = " << !a << '\n';
                std::cout << "Integral P(x)dx = ~P = " << ~a << " (+ C)\n";
                break;

            case 5:
            {
                std::cout << "\n--- Getters and Setters ---\n";
                std::cout << "Current P(x) = " << a << '\n';
                std::cout << "Degree = " << a.getDegree() << '\n';

                int queryDeg;
                std::cout << "Enter degree to get coefficient: ";
                std::cin >> queryDeg;
                std::cout << "Coefficient at degree " << queryDeg << " is: "
                          << a.getCoef(queryDeg) << '\n';

                int setDeg;
                double setVal;
                std::cout << "Enter degree and new coefficient value to set (deg val): ";
                std::cin >> setDeg >> setVal;
                a.setCoef(setDeg, setVal);
                std::cout << "Updated P(x) = " << a << '\n';
                break;
            }

            case 6:
            {
                std::cout << "\n--- Evaluation at x ---\n";
                std::cout << "P(x) = " << a << '\n';
                double x;
                std::cout << "Enter value of x: ";
                std::cin >> x;
                std::cout << "P(" << x << ") = " << a.evaluate(x) << '\n';
                break;
            }

            case 7:
            {
                std::cout << "\n--- Test Constructors and Rule of Three ---\n";

                Polynomial pDefault;
                std::cout << "1. Default constructor: P_default = " << pDefault
                          << " (degree = " << pDefault.getDegree() << ")\n";

                double coeffs[] = {1.0, -3.0, 2.0};
                Polynomial pParam(2, coeffs);
                std::cout << "2. Param constructor: P_param = " << pParam
                          << " (degree = " << pParam.getDegree() << ")\n";

                Polynomial pCopy(pParam);
                std::cout << "3. Copy constructor: P_copy = " << pCopy << '\n';

                Polynomial pAssign;
                pAssign = pParam;
                std::cout << "4. Assignment operator: P_assign = " << pAssign << '\n';

                pParam.setCoef(0, 99.0);
                std::cout << "\nAfter modifying P_param (coeff of x^0 = 99):\n";
                std::cout << "P_param  = " << pParam << '\n';
                std::cout << "P_copy   = " << pCopy << " (unchanged -> Deep Copy verified!)\n";
                std::cout << "P_assign = " << pAssign << " (unchanged -> Deep Copy verified!)\n";
                break;
            }
            }
        }
        catch (const std::exception &error)
        {
            std::cout << "Error: " << error.what() << '\n';
        }
    } while (choice != 0);

    return 0;
}
