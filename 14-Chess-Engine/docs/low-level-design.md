# Chess Engine · Proposed LLD

[Overview](../README.md) · [Requirements](requirements.md) · [HLD](high-level-design.md)

## Can a legal piece movement leave its king in check?

Apply a candidate move to a temporary board. Reject it if the moving side’s king is attacked. Commit only a legal candidate.

```mermaid
classDiagram
    class Game {
        +tryMove()
    }
    class MoveValidator {
        +isLegal()
    }
    class Board {
        +simulate()
    }
    Game --> MoveValidator : consults
    Game --> Board : prepares
    MoveValidator ..> Board : inspects
```

**Acceptance check** · Reject a pinned piece move that exposes the king. Preserve the original board.

[Follow the interaction](../diagrams/)
