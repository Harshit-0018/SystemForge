# Parking rules

[Overview](../README.md) · [Executable examples](../tests/parking_test.cpp)

The caller supplies a nonempty gate label, normalized plate and nonnegative time in whole minutes from one origin. Labels are case-sensitive. Spot IDs are unique across floors. Gate labels identify callers without requiring a gate registry.

| Vehicle | Compatible sizes in order | Hourly fee |
|---|---|---|
| Bike | Bike, car, truck | ₹10 |
| Car | Car, truck | ₹30 |
| Truck | Truck | ₹60 |

- Prefer the smallest suitable size even if a larger spot is on a lower floor. Break remaining ties by floor and then input order.
- A plate can have one active ticket. Reject duplicates even if a different gate or vehicle type is used.
- A full lot returns an empty optional. Invalid input throws `invalid_argument`. Unknown and closed IDs throw `out_of_range`.
- A quote is a snapshot. Recalculate on exit using elapsed minutes, rounding up with one hour minimum. Reject exits before entry. Both overpayment and underpayment leave the ticket open.
- If two gates compete for P7, either can win. A failed admission does not join a waiting list.

The exercise assumes trusted timestamps and exact simulated cash. Reservations, hardware, persistence and payment providers are outside this implementation.
