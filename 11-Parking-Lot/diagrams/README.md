# Parking Lot · Two cars request one spot

[Object model](../docs/low-level-design.md) · [Architecture](../docs/high-level-design.md)

```mermaid
sequenceDiagram
    actor U as Caller
    participant C as ParkingService
    participant A as Spot
    participant B as ParkingTicket
    U->>C: Two cars request one spot
    C->>A: Claim spot P7 for car A
    A-->>C: Claim succeeds
    C->>B: Issue ticket T1
    B-->>C: T1 linked to P7
    C-->>U: Reject the second claim on P7
```

Choose a compatible spot, then claim it and issue one ticket atomically. Closing the ticket releases that same spot.

Two gates may show the same last space. A conditional write selects the winner. Refresh the losing gate before retrying.
