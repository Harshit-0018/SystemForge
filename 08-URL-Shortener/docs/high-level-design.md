# URL Shortener · Proposed HLD

[Overview](../README.md) · [Requirements](requirements.md) · [LLD](low-level-design.md)

## Read caching

```mermaid
flowchart TD
    I["HTTP clients"] --> S["Link service"]
    S --> D[("Unique alias index")]
    S --> W["Redirect cache"]
```

Arrows show dependencies. These components can share one process for the first exercise.

**Failure to test** · Use a unique write at the origin. Limit cache lifetime to the remaining life of the link.

**Expected behavior** · Reserve a custom alias twice for different targets. Preserve the first mapping.
