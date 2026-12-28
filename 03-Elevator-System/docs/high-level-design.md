# Elevator System · Proposed HLD

[Overview](../README.md) · [Requirements](requirements.md) · [LLD](low-level-design.md)

## Coordinating multiple cars

```mermaid
flowchart TD
    I["Hall buttons"] --> S["Group dispatcher"]
    S --> D[("Assignment journal")]
    S --> W["Car controllers"]
```

Arrows show dependencies. These components can share one process for the first exercise.

**Failure to test** · A car can enter maintenance after ranking. Reassign on rejection and use a call ID to suppress duplicate stops.

**Expected behavior** · A car in maintenance must be skipped even when it is closest.
