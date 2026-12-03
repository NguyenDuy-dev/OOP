#include "StandardCinema.h"
#include "VipCinema.h"

#include <iomanip>
#include <iostream>

int main()
{
    StandardCinema standardCinema(5, 8);
    VipCinema vipCinema(5, 8);

    std::cout << std::fixed << std::setprecision(2);

    const double standardPrice = standardCinema.getPrice(3, 4);
    std::cout << "Standard seat (3, 4): " << standardPrice << '\n';
    std::cout << "Booking standard seat: "
              << (standardCinema.book(3, 4) ? "successful" : "unavailable") << '\n';
    std::cout << "Booking it again: "
              << (standardCinema.book(3, 4) ? "successful" : "unavailable") << '\n';
    std::cout << "Standard total: " << standardCinema.getTotal() << "\n\n";

    const double vipPrice = vipCinema.getPrice(3, 4, "Thursday");
    std::cout << "VIP seat (3, 4) on Thursday: " << vipPrice << '\n';
    std::cout << "Booking VIP seat: "
              << (vipCinema.book(3, 4, "Thursday") ? "successful" : "unavailable") << '\n';
    std::cout << "VIP total: " << vipCinema.getTotal() << '\n';

    return 0;
}
