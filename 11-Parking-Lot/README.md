# Parking Lot

**Proposed design** · [All projects](../README.md)

## How do we assign the last compatible spot?

Issue two concurrent requests for one spot. Produce only one active ticket.

![One spot → Two arrivals → A gets P7 → B waits](animations/scenario.svg)

| Explore | Design focus |
|---|---|
| [Requirements](docs/requirements.md) | Rules and acceptance criteria |
| [Low-level design](docs/low-level-design.md) | Spot and ParkingTicket |
| [High-level design](docs/high-level-design.md) | Inventory consistency |
| [Interaction diagram](diagrams/) | Proposed sequence |
| [Replay plan](animations/) | State changes to visualize |

Implementation, tests and performance measurements are pending.
