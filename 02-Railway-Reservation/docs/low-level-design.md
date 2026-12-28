# Railway Reservation · Proposed LLD

[Overview](../README.md) · [Requirements](requirements.md) · [HLD](high-level-design.md)

## Can two passengers share a seat on different legs?

Lock the affected legs in route order. A half-open interval excludes the arrival station, so adjacent trips can share a seat.

```mermaid
classDiagram
    class BookingService {
        +reserve()
    }
    class Journey {
        +overlaps()
    }
    class SeatHold {
        +confirm()
    }
    BookingService --> Journey : uses
    BookingService --> SeatHold : uses
```

**Acceptance check** · Accept A–B and B–C on one seat. Reject an overlapping A–C booking.
