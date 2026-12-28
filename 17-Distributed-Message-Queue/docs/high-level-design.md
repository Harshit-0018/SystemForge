# Distributed Message Queue · Proposed HLD

[Overview](../README.md) · [Requirements](requirements.md) · [LLD](low-level-design.md)

## Consumer recovery

```mermaid
flowchart TD
    I["Consumer group"] --> S["Partition leader"]
    S --> D[("Replicated log")]
    S --> W["Offset store"]
```

Arrows show dependencies. These components can share one process for the first exercise.

**Failure to test** · A crash before committing causes redelivery. Consumers must tolerate processing a message twice.

**Expected behavior** · Restart a consumer before committing its offset. Redeliver the uncommitted message.
