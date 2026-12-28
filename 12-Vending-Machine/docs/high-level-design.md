# Vending Machine · Proposed HLD

[Overview](../README.md) · [Requirements](requirements.md) · [LLD](low-level-design.md)

## Inventory reconciliation

```mermaid
flowchart TD
    I["Customer panel"] --> S["Local state machine"]
    S --> D[("Vend journal")]
    S --> W["Dispenser and coin unit"]
```

Arrows show dependencies. These components can share one process for the first exercise.

**Failure to test** · After power loss, reconcile the recorded refund with the coin unit before retrying. Keep physical stock unchanged on cancellation.

**Expected behavior** · Cancel a funded selection before dispensing. Refund once and keep stock unchanged.
