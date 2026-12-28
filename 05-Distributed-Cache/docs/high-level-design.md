# Distributed Cache · Proposed HLD

[Overview](../README.md) · [Requirements](requirements.md) · [LLD](low-level-design.md)

## Partitioning and replication

```mermaid
flowchart TD
    I["Cache clients"] --> S["Hash ring router"]
    S --> D[("Primary cache shard")]
    S --> W["Replica shard"]
```

Arrows show dependencies. These components can share one process for the first exercise.

**Failure to test** · Publish a ring version during migration. Check the previous owner on a miss until transfer completes.

**Expected behavior** · Add one node to a consistent hash ring and check that keys outside its new range stay put.
