# Distributed Cache · Proposed LLD

[Overview](../README.md) · [Requirements](requirements.md) · [HLD](high-level-design.md)

## Which keys move when a node joins?

Discard expired entries before choosing a live victim. Keep eviction independent of how keys map to shards.

```mermaid
classDiagram
    class CacheShard {
        +put()
    }
    class EvictionPolicy {
        +victim()
    }
    class CacheEntry {
        +expired()
    }
    CacheShard --> EvictionPolicy : uses
    CacheShard --> CacheEntry : uses
```

**Acceptance check** · Add one node to a consistent hash ring and check that keys outside its new range stay put.
