# Distributed File Storage · Proposed LLD

[Overview](../README.md) · [Requirements](requirements.md) · [HLD](high-level-design.md)

## Can a reader recover a missing chunk?

Resolve the ordered chunk list from one manifest version. Verify each chunk before assembly.

```mermaid
classDiagram
    class FileReader {
        +read()
    }
    class Manifest {
        +locate()
    }
    class Chunk {
        +verify()
    }
    FileReader --> Manifest : uses
    FileReader --> Chunk : uses
```

**Acceptance check** · Remove one replica. Reassemble the original bytes using another replica.
