#pragma once
#include <iostream>
#include <vector>
#include <string>

class Cinema
{
private:
    int _row, _col;
    std::vector<std::vector<bool>> _availableSeat;
    double _totalPrice;

public:
    Cinema();
    Cinema(int m, int n);
    ~Cinema();

    bool isValid(int m, int n) const;
    bool isEmpty(int m, int n) const;
    int distanceFromCenter(int m) const;
    virtual double getPrice(int m, int n, std::string day = "") const;
    bool book(int m, int n, std::string day = "");
    double getTotal() const;
};