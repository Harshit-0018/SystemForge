# Distributed File Storage · Proposed HLD

[Overview](../README.md) · [Requirements](requirements.md) · [LLD](low-level-design.md)

## Replica recovery

```mermaid
flowchart TD
    I["File client"] --> S["Read coordinator"]
    S --> D[("Manifest store")]
    S --> W["Chunk replicas"]
```

Arrows show dependencies. These components can share one process for the first exercise.

**Failure to test** · Try another replica on a missing or corrupt chunk. Fail the read if no valid copy remains.

**Expected behavior** · Remove one replica. Reassemble the original bytes using another replica.
