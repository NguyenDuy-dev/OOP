#include "saving_account.h"
#include <stdexcept>

SavingAccount::SavingAccount(const float initialBalance, const int periodMonths, const float annualRatePercent)
    : Account(initialBalance),
      m_periodMonths(periodMonths),
      m_annualRatePercent(annualRatePercent),
      m_monthsSinceLastTransaction(0)
{
}

SavingAccount::~SavingAccount()
{
}

int SavingAccount::getPeriodMonths() const
{
    return m_periodMonths;
}

float SavingAccount::getAnnualRatePercent() const
{
    return m_annualRatePercent;
}

int SavingAccount::getMonthsSinceLastTransaction() const
{
    return m_monthsSinceLastTransaction;
}

float SavingAccount::calculateInterest() const
{
    return getBalance() * (m_annualRatePercent / 100.0f) *
           (static_cast<float>(m_monthsSinceLastTransaction) / 12.0f);
}

void SavingAccount::applyInterest()
{
    Account::deposit(calculateInterest());
    m_monthsSinceLastTransaction = 0;
}

void SavingAccount::deposit(const float amount)
{
    if (amount < 0.0f)
    {
        throw std::invalid_argument("Deposit amount cannot be negative.");
    }

    applyInterest();
    Account::deposit(amount);
}

bool SavingAccount::withdraw(const float amount)
{
    if (amount < 0.0f || getBalance() + calculateInterest() < amount)
    {
        return false;
    }

    applyInterest();
    return Account::withdraw(amount);
}

void SavingAccount::increaseDurationByOneMonth()
{
    ++m_monthsSinceLastTransaction;
}
