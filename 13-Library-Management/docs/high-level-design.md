# Library Management · Proposed HLD

[Overview](../README.md) · [Requirements](requirements.md) · [LLD](low-level-design.md)

## Catalog and circulation

```mermaid
flowchart TD
    I["Library desks"] --> S["Circulation service"]
    S --> D[("Copies and active loans")]
    S --> W["Catalog projection"]
```

Arrows show dependencies. These components can share one process for the first exercise.

**Failure to test** · Two desks may read the same availability. Enforce uniqueness at checkout and refresh the catalog after commit.

**Expected behavior** · Lend one of two copies. The second stays available.
