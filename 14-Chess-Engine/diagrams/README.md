# Chess Engine · Move a pinned piece

[Object model](../docs/low-level-design.md) · [Architecture](../docs/high-level-design.md)

```mermaid
sequenceDiagram
    actor U as Caller
    participant C as Game
    participant A as MoveValidator
    participant B as Board
    U->>C: Move a pinned piece
    C->>B: Simulate move on a copy
    B-->>C: Candidate board
    C->>A: Check candidate move
    A-->>C: King would be exposed
    C->>C: Discard candidate board
    C-->>U: Reject move and keep turn
```

Apply a candidate move to a temporary board. Reject it if the moving side’s king is attacked. Commit only a legal candidate.

Check the expected turn and board version before appending a move. A reconnecting spectator can replay the history.
