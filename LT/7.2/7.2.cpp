#include "saving_account.h"
#include <iomanip>
#include <iostream>

int main()
{
    SavingAccount account(1000.0f, 12, 6.0f);
    account.increaseDurationByOneMonth();
    account.increaseDurationByOneMonth();

    std::cout << std::fixed << std::setprecision(2)
              << "Interest after " << account.getMonthsSinceLastTransaction()
              << " months: " << account.calculateInterest() << '\n';

    account.deposit(100.0f);
    std::cout << "Balance after interest and deposit: " << account.getBalance() << '\n';

    if (account.withdraw(50.0f))
    {
        std::cout << "Balance after withdrawal: " << account.getBalance() << '\n';
    }
    else
    {
        std::cout << "Withdrawal declined.\n";
    }

    return 0;
}
