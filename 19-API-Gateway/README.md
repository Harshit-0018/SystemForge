# API Gateway

**Planned study** · [All projects](../README.md)

## Can one unhealthy service slow down unrelated routes?

Open the breaker for one upstream. Keep a healthy route available.

| Explore | Design focus |
|---|---|
| [Requirements](docs/requirements.md) | Rules and acceptance criteria |
| [Low-level design](docs/low-level-design.md) | Route and CircuitBreaker |
| [High-level design](docs/high-level-design.md) | Service isolation |
| [Interaction diagram](diagrams/) | Proposed sequence |
| [Replay plan](animations/) | State changes to visualize |

Implementation, tests and performance measurements are pending.
