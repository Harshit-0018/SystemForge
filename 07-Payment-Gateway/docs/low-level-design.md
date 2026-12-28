# Payment Gateway · Proposed LLD

[Overview](../README.md) · [Requirements](requirements.md) · [HLD](high-level-design.md)

## What if the client retries after a timeout?

Bind an idempotency key to one request fingerprint. Reuse the original result for an identical retry.

```mermaid
classDiagram
    class PaymentService {
        +submit()
    }
    class Payment {
        +beginAttempt()
    }
    class Attempt {
        +recordResult()
    }
    PaymentService --> Payment : uses
    PaymentService --> Attempt : uses
```

**Acceptance check** · Repeat a successful request with the same key and payload. Return the same payment ID.
