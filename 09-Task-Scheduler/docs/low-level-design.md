# Task Scheduler · Proposed LLD

[Overview](../README.md) · [Requirements](requirements.md) · [HLD](high-level-design.md)

## Who runs a job after a worker stops responding?

A claim advances the lease epoch. Accept completion only from the current epoch.

```mermaid
classDiagram
    class Scheduler {
        +dispatch()
    }
    class Job {
        +claim()
    }
    class RetryPolicy {
        +nextDelay()
    }
    Scheduler --> Job : uses
    Scheduler --> RetryPolicy : uses
```

**Acceptance check** · Expire a lease and reassign the job. Reject completion from the stale worker.
