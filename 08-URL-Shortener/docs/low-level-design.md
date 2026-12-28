# URL Shortener · Proposed LLD

[Overview](../README.md) · [Requirements](requirements.md) · [HLD](high-level-design.md)

## What happens when two links request the same alias?

Reserve an alias once and preserve its target on conflict. A lookup must respect expiration.

```mermaid
classDiagram
    class LinkService {
        +create()
    }
    class AliasRegistry {
        +reserve()
    }
    class ShortLink {
        +resolve()
    }
    LinkService --> AliasRegistry : uses
    LinkService --> ShortLink : uses
```

**Acceptance check** · Reserve a custom alias twice for different targets. Preserve the first mapping.
