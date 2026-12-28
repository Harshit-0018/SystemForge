# Parking Lot · Low-level design

[Implementation](../src/parking.hpp) · [Gate interactions](../diagrams/) · [Tests](../tests/parking_test.cpp)

```mermaid
classDiagram
    class ParkingService {
        +admit()
        +available()
        +quote()
        +pay_and_exit()
    }
    class Bay {
        active
    }
    class Spot {
        floor
        id
        size
    }
    class ParkingTicket {
        id
        plate
        vehicle
        entered
        entry_gate
    }
    ParkingService "1" *-- "*" Bay
    Bay *-- Spot
    Bay "1" *-- "0..1" ParkingTicket
    ParkingService ..> HourlyRate : calculates fee
    ParkingService ..> Receipt : returns
    Receipt *-- ParkingTicket : snapshot
```

## Responsibilities

- **ParkingService** owns the sorted inventory, ID counter and mutex. Callers receive copies, so editing a ticket cannot free a bay.
- **Bay** pairs a fixed spot with an optional active ticket. Admission scans the entire inventory even after finding a spot because the same plate might already occupy a later bay.
- **HourlyRate** is a compile-time Strategy. A pure callable takes vehicle type and elapsed minutes. The flat-rate test replaces it without editing admission or exit logic. Avoid external calls inside the lock.
- **Receipt** captures the ticket before the service clears the bay. If validation or the copy fails, the ticket remains live.

## Complexity

For n bays and bounded string lengths, initialization typically costs O(n log n) for validation and sorting. Each public operation scans at most n bays. Availability returns up to n copies. Other operations use O(1) extra space with the default rate. Stored inventory uses O(n) space.

## Interview questions

**Why a single mutex?** Two gates must agree on both plate uniqueness and bay ownership. One lock protects both rules. It also serializes unrelated floors. Measure contention before replacing it with finer locks.

**Why skip a vehicle factory?** Vehicle types currently differ only in size and price. An enum and pricing policy express those differences. A factory could help if constructing vehicles later involves distinct validation or dependencies.

**Why not just use a concurrent map?** A safe lookup does not make the full check-and-claim sequence atomic. Spot and plate indexes would still need one consistent update.

**How could large lots speed up admission?** Keep ordered free sets per size and indexes for active plates and ticket IDs. Update all indexes under the same lock and test that failed payments leave every index intact.
