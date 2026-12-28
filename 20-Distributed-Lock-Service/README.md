# Distributed Lock Service

**Planned study** · [All projects](../README.md)

## Can a paused owner overwrite newer work?

Grant a new lease after expiry. Reject writes using an older fencing token.

| Explore | Design focus |
|---|---|
| [Requirements](docs/requirements.md) | Rules and acceptance criteria |
| [Low-level design](docs/low-level-design.md) | Lease and FencingToken |
| [High-level design](docs/high-level-design.md) | Coordination under failure |
| [Interaction diagram](diagrams/) | Proposed sequence |
| [Replay plan](animations/) | State changes to visualize |

Implementation, tests and performance measurements are pending.
