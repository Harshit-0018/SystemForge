# Notification System · Proposed HLD

[Overview](../README.md) · [Requirements](requirements.md) · [LLD](low-level-design.md)

## Queue fan-out

```mermaid
flowchart TD
    I["Event producer"] --> S["Delivery coordinator"]
    S --> D[("Per-channel delivery log")]
    S --> W["Channel workers"]
```

Arrows show dependencies. These components can share one process for the first exercise.

**Failure to test** · A worker can lose an acknowledgement. Pass a stable delivery ID to providers that support deduplication.

**Expected behavior** · Deliver email and fail SMS. Retry SMS alone.
