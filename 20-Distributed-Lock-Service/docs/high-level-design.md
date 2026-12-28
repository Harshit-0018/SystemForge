# Distributed Lock Service · Proposed HLD

[Overview](../README.md) · [Requirements](requirements.md) · [LLD](low-level-design.md)

## Coordination under failure

```mermaid
flowchart TD
    I["Lock clients"] --> S["Lease coordinator"]
    S --> D[("Ordered lease ledger")]
    S --> W["Protected resource"]
```

Arrows show dependencies. These components can share one process for the first exercise.

**Failure to test** · The resource must reject tokens below the highest accepted one, even if a paused client resumes.

**Expected behavior** · Grant a new lease after expiry. Reject writes using an older fencing token.
