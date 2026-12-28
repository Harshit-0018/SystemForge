# Parking Lot · Proposed HLD

[Overview](../README.md) · [Requirements](requirements.md) · [LLD](low-level-design.md)

## Inventory consistency

```mermaid
flowchart TD
    I["Entry and exit gates"] --> S["Parking service"]
    S --> D[("Spot and ticket ledger")]
    S --> W["Availability display"]
```

Arrows show dependencies. These components can share one process for the first exercise.

**Failure to test** · Two gates may show the same last space. A conditional write selects the winner. Refresh the losing gate before retrying.

**Expected behavior** · Issue two concurrent requests for one spot. Produce only one active ticket.
