#pragma once

#include <algorithm>
#include <cstdint>
#include <limits>
#include <mutex>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace parking {

enum class Kind { bike, car, truck };
struct Spot {
    int floor;
    std::string id;
    Kind size;
};
struct ParkingTicket {
    std::uint64_t id;
    std::string plate;
    Kind vehicle;
    Spot spot;
    std::string entry_gate;
    int entered; // Minutes from a common origin
};
struct Receipt {
    ParkingTicket ticket;
    std::string exit_gate;
    int exited;
    std::int64_t rupees;
};

struct HourlyRate {
    std::int64_t operator()(Kind vehicle, int minutes) const {
        const int hours = std::max(1, minutes / 60 + (minutes % 60 != 0));
        const std::int64_t rate = vehicle == Kind::bike ? 10 : vehicle == Kind::car ? 30 : 60;
        return rate * hours;
    }
};

// Pricing is a pure strategy. It runs while the lot is locked.
template<class Pricing = HourlyRate>
class ParkingService {
    struct Bay {
        Spot spot;
        std::optional<ParkingTicket> active;
    };
    std::vector<Bay> bays_;
    Pricing pricing_;
    mutable std::mutex mutex_;
    std::uint64_t next_id_ = 1;

    Bay& lookup(std::uint64_t id) {
        for (auto& bay : bays_)
            if (bay.active && bay.active->id == id) return bay;
        throw std::out_of_range("unknown or closed ticket");
    }

    std::int64_t charge(const ParkingTicket& ticket, int now) const {
        if (now < ticket.entered) throw std::invalid_argument("exit before entry");
        auto due = pricing_(ticket.vehicle, now - ticket.entered);
        if (due < 0) throw std::logic_error("negative fee");
        return due;
    }

public:
    explicit ParkingService(std::vector<Spot> spots, Pricing pricing = {})
        : pricing_(std::move(pricing)) {
        std::set<std::string> ids;
        for (auto& spot : spots) {
            if (spot.id.empty() || !ids.insert(spot.id).second)
                throw std::invalid_argument("spot IDs must be unique and nonempty");
            bays_.push_back({std::move(spot), std::nullopt});
        }
        // Stable ties preserve configuration order within a floor and size.
        std::stable_sort(bays_.begin(), bays_.end(), [](const Bay& a, const Bay& b) {
            if (a.spot.size != b.spot.size) return a.spot.size < b.spot.size;
            return a.spot.floor < b.spot.floor;
        });
    }

    std::optional<ParkingTicket> admit(std::string gate, std::string plate,
                                       Kind vehicle, int now) {
        if (gate.empty() || plate.empty() || now < 0)
            throw std::invalid_argument("invalid entry");
        std::lock_guard lock(mutex_);
        Bay* choice = nullptr;
        for (auto& bay : bays_) {
            if (bay.active && bay.active->plate == plate)
                throw std::invalid_argument("plate already parked");
            if (!choice && !bay.active && bay.spot.size >= vehicle)
                choice = &bay;
        }
        if (!choice) return std::nullopt;
        if (next_id_ == std::numeric_limits<std::uint64_t>::max())
            throw std::overflow_error("ticket IDs exhausted");
        ParkingTicket ticket{next_id_, std::move(plate), vehicle, choice->spot,
                             std::move(gate), now};
        choice->active.emplace(ticket);
        ++next_id_;
        return ticket;
    }

    std::vector<Spot> available(Kind vehicle) const {
        std::lock_guard lock(mutex_);
        std::vector<Spot> free;
        for (const auto& bay : bays_)
            if (!bay.active && bay.spot.size >= vehicle) free.push_back(bay.spot);
        return free;
    }

    std::int64_t quote(std::uint64_t id, int now) {
        std::lock_guard lock(mutex_);
        return charge(*lookup(id).active, now);
    }

    // Simulated exact cash payment. A failed payment must keep the bay occupied.
    Receipt pay_and_exit(std::string gate, std::uint64_t id, int now, std::int64_t paid) {
        if (gate.empty()) throw std::invalid_argument("missing exit gate");
        std::lock_guard lock(mutex_);
        auto& bay = lookup(id);
        auto due = charge(*bay.active, now);
        if (paid != due) throw std::invalid_argument("incorrect amount");
        Receipt receipt{*bay.active, std::move(gate), now, due};
        bay.active.reset();
        return receipt;
    }
};

} // namespace parking
