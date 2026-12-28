# Distributed Message Queue · Proposed LLD

[Overview](../README.md) · [Requirements](requirements.md) · [HLD](high-level-design.md)

## What happens after a crash before acknowledgement?

Read from the next uncommitted offset. Advance it only after processing a contiguous batch.

```mermaid
classDiagram
    class Broker {
        +poll()
    }
    class Partition {
        +read()
    }
    class ConsumerOffset {
        +commit()
    }
    Broker --> Partition : uses
    Broker --> ConsumerOffset : uses
```

**Acceptance check** · Restart a consumer before committing its offset. Redeliver the uncommitted message.
