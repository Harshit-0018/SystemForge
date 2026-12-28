# Parking Lot · From one process to several gates

[Running design](low-level-design.md) · [Requirements](requirements.md)

Today each gate calls the same in-memory service. A mutex protects one instance. Separate server processes would have separate locks and could both sell P7.

## Proposed distributed extension

```mermaid
flowchart TD
    G["Gate clients"] --> A["Parking API replicas"]
    A --> D[("Spot and ticket database")]
    A --> P["Payment provider"]
    D --> O["Committed availability events"]
    O --> V["Display projection"]
    V --> G
```

1. Route a request with a stable request ID to any replica. In a transaction, claim a compatible bay and create the ticket. Enforce unique active tickets per spot and normalized plate. Retry a lost claim against the next candidate.
2. Commit the admission result and an outbox event together. A repeated request returns the stored result. Treat the display as a hint because events can lag.
3. On exit, persist a payment attempt and use its ID for provider retries. Avoid holding a database lock during the provider call. Reconcile uncertain results before trying again.
4. After confirmed payment, close the ticket and publish the release through the outbox in one transaction. Duplicate confirmations return the saved receipt.

**Failure drill** · Stop one replica after a payment succeeds but before local confirmation. Recover the attempt through the provider, then verify that one receipt exists and P7 was released once.
