# Two gates, one car spot

[Run the scenario](../README.md) · [See the race tests](../tests/parking_test.cpp)

```mermaid
sequenceDiagram
    participant N as North gate
    participant L as ParkingService
    participant S as South gate
    participant W as West exit
    N->>L: Admit car A
    L->>L: Lock, select P7, store ticket, unlock
    L-->>N: Ticket 1
    S->>L: Admit car B
    L-->>S: No compatible spot
    W->>L: Exit ticket 1 after 61 minutes
    alt Amount differs from INR 60
        L-->>W: Reject and retain P7
    else Exact payment
        L->>L: Copy receipt and clear P7 under lock
        L-->>W: Receipt
        S->>L: Retry car B
        L-->>S: Ticket 2 for P7
    end
```

A wins in the deterministic demo. In the concurrent test, the winner depends on scheduling. The invariant is exactly one active ticket for P7.
