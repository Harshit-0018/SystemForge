# Rate Limiter · Proposed LLD

[Overview](../README.md) · [Requirements](requirements.md) · [HLD](high-level-design.md)

## What happens when a burst empties the bucket?

Refill from elapsed time, cap at capacity and subtract only on admission. Inject a clock to test boundary times.

```mermaid
classDiagram
    class RateLimiter {
        +allow()
    }
    class TokenBucket {
        +consume()
    }
    class Clock {
        +now()
    }
    RateLimiter --> TokenBucket : uses
    RateLimiter --> Clock : uses
```

**Acceptance check** · Use both tokens, deny the third request, then admit one after one refill interval.
