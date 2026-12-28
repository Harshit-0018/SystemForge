# Elevator System · Car A enters maintenance

[Object model](../docs/low-level-design.md) · [Architecture](../docs/high-level-design.md)

```mermaid
sequenceDiagram
    actor U as Caller
    participant C as GroupController
    participant A as Dispatcher
    participant B as Car
    U->>C: Car A enters maintenance
    C->>A: Rank A and B
    A-->>C: B is available
    C->>B: Ask B to accept floor 4
    B-->>C: B accepts the stop
    C-->>U: Assign B only
```

The dispatcher ranks eligible cars by direction and distance. Each car checks its own mode before accepting a stop.

A car can enter maintenance after ranking. Reassign on rejection and use a call ID to suppress duplicate stops.
