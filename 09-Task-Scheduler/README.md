# Task Scheduler

**Planned study** · [All projects](../README.md)

## Who runs a job after a worker stops responding?

Expire a lease and reassign the job. Reject completion from the stale worker.

| Explore | Design focus |
|---|---|
| [Requirements](docs/requirements.md) | Rules and acceptance criteria |
| [Low-level design](docs/low-level-design.md) | Job and RetryPolicy |
| [High-level design](docs/high-level-design.md) | Worker leases |
| [Interaction diagram](diagrams/) | Proposed sequence |
| [Replay plan](animations/) | State changes to visualize |

Implementation, tests and performance measurements are pending.
