# Distributed Lock Service · Proposed LLD

[Overview](../README.md) · [Requirements](requirements.md) · [HLD](high-level-design.md)

## Can a paused owner overwrite newer work?

A fresh grant receives a strictly increasing token. Renewal requires the current owner and a live lease.

```mermaid
classDiagram
    class LockService {
        +acquire()
    }
    class Lease {
        +renew()
    }
    class FencingToken {
        +compare()
    }
    LockService --> Lease : uses
    LockService --> FencingToken : uses
```

**Acceptance check** · Grant a new lease after expiry. Reject writes using an older fencing token.
