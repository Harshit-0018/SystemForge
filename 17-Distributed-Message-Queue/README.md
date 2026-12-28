# Distributed Message Queue

**Planned study** · [All projects](../README.md)

## What happens after a crash before acknowledgement?

Restart a consumer before committing its offset. Redeliver the uncommitted message.

| Explore | Design focus |
|---|---|
| [Requirements](docs/requirements.md) | Rules and acceptance criteria |
| [Low-level design](docs/low-level-design.md) | Partition and ConsumerOffset |
| [High-level design](docs/high-level-design.md) | Consumer recovery |
| [Interaction diagram](diagrams/) | Proposed sequence |
| [Replay plan](animations/) | State changes to visualize |

Implementation, tests and performance measurements are pending.
