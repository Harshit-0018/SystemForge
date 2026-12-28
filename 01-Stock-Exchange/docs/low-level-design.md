# Who gets filled first?

[Exchange overview](../README.md) · [Sequence](../diagrams/) · [Architecture](high-level-design.md)

Use integer price ticks and whole-share quantities. For this example one tick is ₹0.01, so ₹500 is 50,000 ticks. Each price level holds a first-in, first-out queue. Lower asks and higher bids have priority.

```mermaid
classDiagram
    class MatchingEngine {
        +submit(order)
    }
    class OrderBook {
        +bestOpposite(side)
        +rest(order)
        +removeEmptyLevel()
    }
    class PriceLevel {
        +front()
        +enqueue(order)
        +removeFilled()
    }
    class Order {
        id
        side
        limitTicks
        remaining
        sequence
    }
    class Fill {
        makerId
        takerId
        quantity
        priceTicks
    }
    MatchingEngine --> OrderBook : updates
    OrderBook "1" *-- "*" PriceLevel
    PriceLevel "1" *-- "*" Order
    MatchingEngine ..> Fill : emits
```

The engine compares the incoming limit with the best opposite price. If they cross, trade the smaller remaining quantity at the resting price. Remove a filled head immediately. A partial fill keeps its original position. Repeat until the incoming order is filled or its remainder must rest.

**Invariant** · For each accepted order, original quantity equals filled quantity plus remaining quantity in this model. After matching, no bid may equal or exceed the best ask.

An ordered map per side makes a price level easy to find in logarithmic time. A queue preserves ties without sorting again. Arbitrary cancellation would make a plain queue inconvenient, so revisit that choice when cancellations enter scope.
