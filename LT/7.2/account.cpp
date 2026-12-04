#include "account.h"

Account::Account(const float initialBalance)
    : m_balance(initialBalance)
{
}

Account::~Account()
{
}

float Account::getBalance() const
{
    return m_balance;
}

void Account::deposit(const float amount)
{
    m_balance += amount;
}

bool Account::withdraw(const float amount)
{
    if (amount < 0.0f || m_balance < amount)
    {
        return false;
    }

    m_balance -= amount;
    return true;
}
