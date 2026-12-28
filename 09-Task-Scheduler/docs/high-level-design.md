# Task Scheduler · Proposed HLD

[Overview](../README.md) · [Requirements](requirements.md) · [LLD](low-level-design.md)

## Worker leases

```mermaid
flowchart TD
    I["Submission API"] --> S["Lease coordinator"]
    S --> D[("Jobs and lease epochs")]
    S --> W["Worker pool"]
```

Arrows show dependencies. These components can share one process for the first exercise.

**Failure to test** · A worker can finish after reassignment. Compare the epoch during commit and make external effects idempotent.

**Expected behavior** · Expire a lease and reassign the job. Reject completion from the stale worker.
