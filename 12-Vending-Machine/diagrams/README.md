# Vending Machine · Cancel a funded selection

[Object model](../docs/low-level-design.md) · [Architecture](../docs/high-level-design.md)

```mermaid
sequenceDiagram
    actor U as Caller
    participant C as Machine
    participant A as Selection
    participant B as Credit
    U->>C: Cancel a funded selection
    C->>C: Record refund pending
    C->>A: Clear the pending selection
    A-->>C: Item stays in stock
    C->>B: Refund recorded credit once
    B-->>C: Refund confirmed
    C-->>U: Return to idle
```

Only a funded selection can transition to refund pending. Record the refund amount before clearing the selection.

After power loss, reconcile the recorded refund with the coin unit before retrying. Keep physical stock unchanged on cancellation.
