#include "parking.hpp"
#include <iostream>

int main() {
    using namespace parking;
    ParkingService<> lot({{1, "P7", Kind::car}, {2, "B1", Kind::bike}});
    std::cout << "Free car spots: " << lot.available(Kind::car).size() << '\n';
    auto a = lot.admit("North", "A", Kind::car, 0).value();
    std::cout << "A gets " << a.spot.id << " on floor " << a.spot.floor << '\n';
    auto b = lot.admit("South", "B", Kind::car, 0);
    std::cout << "B: " << (b ? "admitted" : "no compatible spot") << '\n';
    auto due = lot.quote(a.id, 61);
    auto receipt = lot.pay_and_exit("West", a.id, 61, due);
    std::cout << "A pays INR " << receipt.rupees << " after 61 minutes\n";
    auto retry = lot.admit("South", "B", Kind::car, 62).value();
    std::cout << "B retries and gets " << retry.spot.id << '\n';
}
