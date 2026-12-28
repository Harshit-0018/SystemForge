# Chess Engine · Proposed HLD

[Overview](../README.md) · [Requirements](requirements.md) · [LLD](low-level-design.md)

## Authoritative game state

```mermaid
flowchart TD
    I["Player clients"] --> S["Game owner by match"]
    S --> D[("Move history")]
    S --> W["Spectator feed"]
```

Arrows show dependencies. These components can share one process for the first exercise.

**Failure to test** · Check the expected turn and board version before appending a move. A reconnecting spectator can replay the history.

**Expected behavior** · Reject a pinned piece move that exposes the king. Preserve the original board.
