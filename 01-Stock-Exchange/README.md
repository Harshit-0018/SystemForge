# Stock Exchange

**First design draft** · [All projects](../README.md)

## Two sellers offer the same price. Who gets filled first?

An earlier sell order for 60 and a later one for 40 meet a buy for 75. Fill 60 then 15.

![Buyer requests 75 shares. Sellers fill 60 and 15, leaving 25 for sale.](animations/scenario.svg)

| Explore | Design focus |
|---|---|
| [Requirements](docs/requirements.md) | Rules and acceptance criteria |
| [Low-level design](docs/low-level-design.md) | OrderBook and MatchingEngine |
| [High-level design](docs/high-level-design.md) | Sequencing by symbol |
| [Interaction diagram](diagrams/) | Proposed sequence |
| [Replay plan](animations/) | State changes to visualize |

Implementation, tests and performance measurements are pending.
