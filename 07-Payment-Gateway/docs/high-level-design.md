# Payment Gateway · Proposed HLD

[Overview](../README.md) · [Requirements](requirements.md) · [LLD](low-level-design.md)

## Idempotent retries

```mermaid
flowchart TD
    I["Merchant API"] --> S["Payment coordinator"]
    S --> D[("Payment and key ledger")]
    S --> W["Provider adapter"]
```

Arrows show dependencies. These components can share one process for the first exercise.

**Failure to test** · A timeout leaves the outcome unknown. Reconcile with the provider before attempting another charge.

**Expected behavior** · Repeat a successful request with the same key and payload. Return the same payment ID.
