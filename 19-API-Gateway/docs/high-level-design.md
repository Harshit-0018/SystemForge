# API Gateway · Proposed HLD

[Overview](../README.md) · [Requirements](requirements.md) · [LLD](low-level-design.md)

## Service isolation

```mermaid
flowchart TD
    I["API clients"] --> S["Route dispatcher"]
    S --> D[("Per-upstream breaker state")]
    S --> W["Upstream services"]
```

Arrows show dependencies. These components can share one process for the first exercise.

**Failure to test** · Partition failure counters by destination so one unhealthy service cannot block an unrelated route.

**Expected behavior** · Open the breaker for one upstream. Keep a healthy route available.
