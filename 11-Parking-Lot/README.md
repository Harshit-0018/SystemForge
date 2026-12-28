# Parking Lot · One spot, two gates

[SystemForge](../README.md) / Level 1 · Object-Oriented Design · **C++20**

Two drivers see P7 on the availability board. Both reach a gate before the board refreshes. Who gets the spot?

The first successful admission wins. Every gate uses one service, and that service checks availability and issues the ticket under the same lock. The other driver can retry after the first driver pays and leaves.

![A takes P7, B is turned away, A pays ₹60 after 61 minutes and B retries successfully.](animations/scenario.svg)

[Source](src/parking.hpp) · [Demo](src/main.cpp) · [Tests](tests/parking_test.cpp) · [Requirements](docs/requirements.md) · [LLD](docs/low-level-design.md) · [HLD](docs/high-level-design.md)

## Run locally

From the repository root with GNU Make and a C++20 compiler supporting threads and barriers. Tested on Linux with GCC 14.2.

```sh
cd 11-Parking-Lot
make demo
make test
```

The demo uses a fixed arrival order so the output is repeatable. The tests race eight threads and allow any one to win.

```text
Free car spots: 1
A gets P7 on floor 1
B: no compatible spot
A pays INR 60 after 61 minutes
B retries and gets P7
```

## How the design works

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

Each bay holds either one active ticket or none. That single value tells the availability board whether the spot is free. There is no separate occupied flag to keep in sync. [Follow a request across the gates](diagrams/).

| Decision | Rule |
|---|---|
| Where to park | Smallest compatible size, then lowest floor, then configuration order |
| What to charge | ₹10 per bike, ₹30 per car, ₹60 per truck per started hour, one hour minimum |
| When to release | Only after a successful exact-amount simulated payment |
| What happens on restart | In-memory tickets disappear. [Durable storage is a proposed extension](docs/high-level-design.md). |

## What the tests check

Nine cases cover spot IDs, allocation across floors, incompatible vehicles, duplicate plates and invalid input, time boundaries, rejected payments and stale tickets, an alternate pricing strategy, concurrent admission and concurrent exit.

**Try a change.** Replace the hourly strategy with a daily cap. Start with the flat-rate test, then check the minute just before and after the cap. Which classes need to change?

[Replay notes](animations/) · [Complexity and interview questions](docs/low-level-design.md)
