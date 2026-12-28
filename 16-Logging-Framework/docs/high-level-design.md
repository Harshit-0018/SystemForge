# Logging Framework · Proposed HLD

[Overview](../README.md) · [Requirements](requirements.md) · [LLD](low-level-design.md)

## Backpressure

```mermaid
flowchart TD
    I["Application threads"] --> S["Bounded queue"]
    S --> D[("Dropped record counter")]
    S --> W["Sink worker"]
```

Arrows show dependencies. These components can share one process for the first exercise.

**Failure to test** · Expose the counter independently of the congested sink. A crash can lose buffered records.

**Expected behavior** · Fill a bounded queue under a drop-newest policy. Count each discarded record.
