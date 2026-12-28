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

## Where patterns could help

| Responsibility | Candidate design | When to add it |
|---|---|---|
| Validate and construct orders | OrderFactory | Market and limit orders require different fields |
| Allocate fills | MatchingStrategy | A second allocation policy needs comparison with price-time priority |
| Manage lifecycle | OrderState | Cancellation and partial fills create invalid transitions |
| Notify subscribers | MarketDataPublisher using Observer | More than one view consumes a fill |
| Persist orders | OrderRepository | A second storage implementation is useful for recovery tests |
| Represent requests | OrderCommand | Replay must distinguish submission, amendment and cancellation |

Keep the first version focused on the queue. Extract an interface when its alternatives can be tested against the same examples.
