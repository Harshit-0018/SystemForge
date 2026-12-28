# Rate Limiter

**Planned study** · [All projects](../README.md)

## What happens when a burst empties the bucket?

Use both tokens, deny the third request, then admit one after one refill interval.

| Explore | Design focus |
|---|---|
| [Requirements](docs/requirements.md) | Rules and acceptance criteria |
| [Low-level design](docs/low-level-design.md) | TokenBucket and Clock |
| [High-level design](docs/high-level-design.md) | Shared quotas |
| [Interaction diagram](diagrams/) | Proposed sequence |
| [Replay plan](animations/) | State changes to visualize |

Implementation, tests and performance measurements are pending.
