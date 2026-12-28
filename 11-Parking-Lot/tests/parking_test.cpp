#include "parking.hpp"
#include <atomic>
#include <barrier>
#include <iostream>
#include <thread>

using namespace parking;
using enum parking::Kind;

void check(bool ok) {
    if (!ok) throw std::runtime_error("check failed");
}
template<class Error, class F>
void expect(F action) {
    try { action(); }
    catch (const Error&) { return; }
    throw std::runtime_error("expected rejection");
}

void race(auto action) {
    std::barrier start(8);
    std::vector<std::jthread> threads;
    for (int i = 0; i < 8; ++i)
        threads.emplace_back([&, i] {
            start.arrive_and_wait();
            action(i);
        });
    // jthread joins before the barrier goes out of scope.
}

int main() {
    auto test = [](const char* name, auto run) {
        std::cout << name << std::flush;
        run();
        std::cout << " ... PASS\n";
    };
    test("unique spots", [] {
        expect<std::invalid_argument>([]{ ParkingService<> lot({{1,"A",car},{2,"A",bike}}); });
    });
    test("smallest suitable spot then lowest floor", [] {
        ParkingService<> lot({{0,"L",truck},{2,"C2",car},{1,"C1",car},{3,"B",bike}});
        check(lot.admit("N","1",bike,0).value().spot.id=="B");
        check(lot.admit("N","2",car,0).value().spot.id=="C1");
        check(lot.admit("S","3",car,0).value().spot.id=="C2");
        check(lot.admit("S","4",car,0).value().spot.id=="L");
        check(lot.available(bike).empty());
    });
    test("incompatible size", [] {
        ParkingService<> lot({{1,"B",bike}});
        check(!lot.admit("N","A",car,0));
        check(lot.available(bike).size()==1);
    });
    test("invalid entry and duplicate plate", [] {
        ParkingService<> lot({{1,"A",car},{1,"B",car}});
        expect<std::invalid_argument>([&]{ lot.admit("","X",car,0); });
        expect<std::invalid_argument>([&]{ lot.admit("N","X",car,-1); });
        lot.admit("N","X",car,0);
        expect<std::invalid_argument>([&]{ lot.admit("S","X",bike,1); });
        check(lot.available(car).size()==1);
    });
    test("rounding and time validation", [] {
        ParkingService<> lot({{1,"A",car}});
        auto id=lot.admit("N","X",car,5).value().id;
        expect<std::invalid_argument>([&]{ lot.quote(id,4); });
        check(lot.quote(id,5)==30 && lot.quote(id,65)==30 && lot.quote(id,66)==60);
        check(HourlyRate{}(truck,120)==120 && HourlyRate{}(bike,1)==10);
    });
    test("payment retry and ticket reuse protection", [] {
        ParkingService<> lot({{1,"A",car}});
        auto id=lot.admit("N","X",car,0).value().id;
        for (int paid : {30, 61})
            expect<std::invalid_argument>([&]{ lot.pay_and_exit("W",id,61,paid); });
        check(lot.available(car).empty());
        auto receipt=lot.pay_and_exit("W",id,61,60);
        check(receipt.rupees==60 && receipt.exit_gate=="W");
        check(lot.admit("S","X",car,62).value().id!=id);
        expect<std::out_of_range>([&]{ lot.pay_and_exit("W",id,63,60); });
        check(lot.available(car).empty());
    });
    test("flat rate strategy", [] {
        auto flat=[](Kind,int){return 25;};
        ParkingService<decltype(flat)> lot({{1,"B",bike}},flat);
        check(lot.quote(lot.admit("N","X",bike,0).value().id,600)==25);
    });
    test("eight gates compete for P7", [] {
        ParkingService<> lot({{1,"P7",car}});
        std::atomic<int> wins{0};
        race([&](int i){
            if (lot.admit(std::to_string(i),std::to_string(i),car,0)) ++wins;
        });
        check(wins==1 && lot.available(car).empty());
    });
    test("eight exits race on one ticket", [] {
        ParkingService<> lot({{1,"P7",car}});
        auto id=lot.admit("N","X",car,0).value().id;
        std::atomic<int> receipts{0};
        race([&](int i){
            try { lot.pay_and_exit(std::to_string(i),id,1,30); ++receipts; }
            catch (const std::out_of_range&) {}
        });
        check(receipts==1 && lot.available(car).size()==1);
    });
}
