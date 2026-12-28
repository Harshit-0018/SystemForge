# Library Management · Proposed LLD

[Overview](../README.md) · [Requirements](requirements.md) · [HLD](high-level-design.md)

## Is availability tracked per title or per copy?

A title can have many copies. Open a loan against a copy ID and allow at most one active loan per ID.

```mermaid
classDiagram
    class Circulation {
        +checkout()
    }
    class BookCopy {
        +markLoaned()
    }
    class Loan {
        +returnCopy()
    }
    Circulation --> BookCopy : updates
    Circulation --> Loan : uses
    Loan --> BookCopy : identifies
```

**Acceptance check** · Lend one of two copies. The second stays available.

[Follow the interaction](../diagrams/)
