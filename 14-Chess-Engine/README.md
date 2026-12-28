# Chess Engine

**Proposed design** · [All projects](../README.md)

## Can a legal piece movement leave its king in check?

Reject a pinned piece move that exposes the king. Preserve the original board.

![Pinned piece → Try move → King exposed → Move denied](animations/scenario.svg)

| Explore | Design focus |
|---|---|
| [Requirements](docs/requirements.md) | Rules and acceptance criteria |
| [Low-level design](docs/low-level-design.md) | Board and MoveValidator |
| [High-level design](docs/high-level-design.md) | Authoritative game state |
| [Interaction diagram](diagrams/) | Proposed sequence |
| [Replay plan](animations/) | State changes to visualize |

Implementation, tests and performance measurements are pending.
