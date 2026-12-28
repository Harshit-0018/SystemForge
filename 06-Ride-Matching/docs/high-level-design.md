# Ride Matching · Proposed HLD

[Overview](../README.md) · [Requirements](requirements.md) · [LLD](low-level-design.md)

## Geospatial search

```mermaid
flowchart TD
    I["Rider and driver apps"] --> S["Offer coordinator"]
    S --> D[("Assignment ledger")]
    S --> W["Location index"]
```

Arrows show dependencies. These components can share one process for the first exercise.

**Failure to test** · Location search can be stale. Enforce one active assignment per driver in the ledger.

**Expected behavior** · Accept two offers concurrently for one driver. Only one assignment may succeed.
