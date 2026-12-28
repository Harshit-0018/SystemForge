# Logging Framework

**Planned study** · [All projects](../README.md)

## What happens when a sink falls behind?

Fill a bounded queue under a drop-newest policy. Count each discarded record.

| Explore | Design focus |
|---|---|
| [Requirements](docs/requirements.md) | Rules and acceptance criteria |
| [Low-level design](docs/low-level-design.md) | LogRecord and Sink |
| [High-level design](docs/high-level-design.md) | Backpressure |
| [Interaction diagram](diagrams/) | Proposed sequence |
| [Replay plan](animations/) | State changes to visualize |

Implementation, tests and performance measurements are pending.
