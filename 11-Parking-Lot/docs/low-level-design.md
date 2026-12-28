# Parking Lot · Proposed LLD

[Overview](../README.md) · [Requirements](requirements.md) · [HLD](high-level-design.md)

## How do we assign the last compatible spot?

Choose a compatible spot, then claim it and issue one ticket atomically. Closing the ticket releases that same spot.

```mermaid
classDiagram
    class ParkingService {
        +admit()
    }
    class Spot {
        +claim()
    }
    class ParkingTicket {
        +close()
    }
    ParkingService --> Spot : reserves
    ParkingService --> ParkingTicket : uses
    ParkingTicket --> Spot : identifies
```

**Acceptance check** · Issue two concurrent requests for one spot. Produce only one active ticket.

[Follow the interaction](../diagrams/)
