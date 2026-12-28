# Library Management · Check out copy C1

[Object model](../docs/low-level-design.md) · [Architecture](../docs/high-level-design.md)

```mermaid
sequenceDiagram
    actor U as Caller
    participant C as Circulation
    participant A as BookCopy
    participant B as Loan
    U->>C: Check out copy C1
    C->>A: Mark C1 on loan
    A-->>C: C2 remains free
    C->>B: Open loan for C1
    B-->>C: Loan recorded
    C-->>U: Show one available copy
```

A title can have many copies. Open a loan against a copy ID and allow at most one active loan per ID.

Two desks may read the same availability. Enforce uniqueness at checkout and refresh the catalog after commit.
