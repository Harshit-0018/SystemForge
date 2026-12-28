# Rate Limiter · Proposed HLD

[Overview](../README.md) · [Requirements](requirements.md) · [LLD](low-level-design.md)

## Shared quotas

```mermaid
flowchart TD
    I["API gateways"] --> S["Quota owner by key"]
    S --> D[("Token count and refill time")]
    S --> W["Usage metrics"]
```

Arrows show dependencies. These components can share one process for the first exercise.

**Failure to test** · Refill and debit must be atomic per key. Two gateways observing one token cannot both spend it.

**Expected behavior** · Use both tokens, deny the third request, then admit one after one refill interval.
