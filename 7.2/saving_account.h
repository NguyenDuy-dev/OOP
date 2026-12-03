#pragma once
#include "account.h"

class SavingAccount : public Account
{
public:
    SavingAccount(float initialBalance, int periodMonths, float annualRatePercent);
    ~SavingAccount();

    int getPeriodMonths() const;
    float getAnnualRatePercent() const;
    int getMonthsSinceLastTransaction() const;
    float calculateInterest() const;
    void deposit(float amount);
    bool withdraw(float amount);
    void increaseDurationByOneMonth();

private:
    void applyInterest();

    int m_periodMonths;
    float m_annualRatePercent;
    int m_monthsSinceLastTransaction;
};
