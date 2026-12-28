# Logging Framework · Proposed LLD

[Overview](../README.md) · [Requirements](requirements.md) · [HLD](high-level-design.md)

## What happens when a sink falls behind?

Under drop-newest, a full queue rejects the incoming record and increments a counter without blocking the caller.

```mermaid
classDiagram
    class AsyncLogger {
        +offer()
    }
    class LogRecord {
        +format()
    }
    class Sink {
        +write()
    }
    AsyncLogger --> LogRecord : uses
    AsyncLogger --> Sink : uses
```

**Acceptance check** · Fill a bounded queue under a drop-newest policy. Count each discarded record.
