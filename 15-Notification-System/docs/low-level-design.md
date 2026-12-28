# Notification System · Proposed LLD

[Overview](../README.md) · [Requirements](requirements.md) · [HLD](high-level-design.md)

## How should a failed channel retry?

Track each recipient and channel separately. Retry only a failed delivery with its original key.

```mermaid
classDiagram
    class Notifier {
        +send()
    }
    class Delivery {
        +retry()
    }
    class Channel {
        +dispatch()
    }
    Notifier --> Delivery : uses
    Notifier --> Channel : uses
```

**Acceptance check** · Deliver email and fail SMS. Retry SMS alone.
