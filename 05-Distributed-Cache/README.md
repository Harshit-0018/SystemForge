# Distributed Cache

**Planned study** · [All projects](../README.md)

## Which keys move when a node joins?

Add one node to a consistent hash ring and check that keys outside its new range stay put.

| Explore | Design focus |
|---|---|
| [Requirements](docs/requirements.md) | Rules and acceptance criteria |
| [Low-level design](docs/low-level-design.md) | CacheEntry and EvictionPolicy |
| [High-level design](docs/high-level-design.md) | Partitioning and replication |
| [Interaction diagram](diagrams/) | Proposed sequence |
| [Replay plan](animations/) | State changes to visualize |

Implementation, tests and performance measurements are pending.
