#include "Cinema.h"

class VipCinema : public Cinema
{
public:
    VipCinema(int m, int n);
    ~VipCinema();

    double getPrice(int m, int n, std::string day = "") const override;
};