# Distributed File Storage

**Planned study** · [All projects](../README.md)

## Can a reader recover a missing chunk?

Remove one replica. Reassemble the original bytes using another replica.

| Explore | Design focus |
|---|---|
| [Requirements](docs/requirements.md) | Rules and acceptance criteria |
| [Low-level design](docs/low-level-design.md) | Chunk and Manifest |
| [High-level design](docs/high-level-design.md) | Replica recovery |
| [Interaction diagram](diagrams/) | Proposed sequence |
| [Replay plan](animations/) | State changes to visualize |

Implementation, tests and performance measurements are pending.
