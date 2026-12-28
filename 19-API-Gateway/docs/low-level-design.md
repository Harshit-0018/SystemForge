# API Gateway · Proposed LLD

[Overview](../README.md) · [Requirements](requirements.md) · [HLD](high-level-design.md)

## Can one unhealthy service slow down unrelated routes?

Resolve the upstream first and check only its breaker. Permit limited probes after cooldown.

```mermaid
classDiagram
    class Gateway {
        +forward()
    }
    class Route {
        +resolve()
    }
    class CircuitBreaker {
        +allow()
    }
    Gateway --> Route : uses
    Gateway --> CircuitBreaker : uses
```

**Acceptance check** · Open the breaker for one upstream. Keep a healthy route available.
