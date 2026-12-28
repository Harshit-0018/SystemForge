# Vending Machine

**Proposed design** · [All projects](../README.md)

## When should the machine return credit?

Cancel a funded selection before dispensing. Refund once and keep stock unchanged.

![₹20 paid → Cancel → ₹20 returned → Stock intact](animations/scenario.svg)

| Explore | Design focus |
|---|---|
| [Requirements](docs/requirements.md) | Rules and acceptance criteria |
| [Low-level design](docs/low-level-design.md) | Selection and Credit |
| [High-level design](docs/high-level-design.md) | Inventory reconciliation |
| [Interaction diagram](diagrams/) | Proposed sequence |
| [Replay plan](animations/) | State changes to visualize |

Implementation, tests and performance measurements are pending.
