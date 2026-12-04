#pragma once

class Account
{
public:
    Account(float initialBalance = 0.0f);
    ~Account();

    float getBalance() const;
    void deposit(float amount);
    bool withdraw(float amount);

private:
    float m_balance;
};
