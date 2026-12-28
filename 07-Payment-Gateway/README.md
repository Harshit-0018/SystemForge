# Payment Gateway

**Planned study** · [All projects](../README.md)

## What if the client retries after a timeout?

Repeat a successful request with the same key and payload. Return the same payment ID.

| Explore | Design focus |
|---|---|
| [Requirements](docs/requirements.md) | Rules and acceptance criteria |
| [Low-level design](docs/low-level-design.md) | Payment and Attempt |
| [High-level design](docs/high-level-design.md) | Idempotent retries |
| [Interaction diagram](diagrams/) | Proposed sequence |
| [Replay plan](animations/) | State changes to visualize |

Implementation, tests and performance measurements are pending.
