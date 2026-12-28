# Ride Matching · Proposed LLD

[Overview](../README.md) · [Requirements](requirements.md) · [HLD](high-level-design.md)

## Can two riders claim the same driver?

A pending offer can become accepted only if its driver is still available. Commit both changes together.

```mermaid
classDiagram
    class MatchService {
        +accept()
    }
    class RideOffer {
        +claim()
    }
    class Driver {
        +assign()
    }
    MatchService --> RideOffer : uses
    MatchService --> Driver : uses
```

**Acceptance check** · Accept two offers concurrently for one driver. Only one assignment may succeed.
