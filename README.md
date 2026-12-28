# SystemForge

I'm Harshit Singh, and I'm learning system design with a focus on low-level design (LLD). SystemForge is where I'm building a collection of open-source projects in one repository, one design problem at a time.

I want to understand what happens between a requirement and a working system. If two people try to book the same seat, which object decides who gets it? What changes when the requests reach two different servers? Each project starts with a question like that and connects the class design to the wider architecture.

**Start here** · [Stock exchange walkthrough](01-Stock-Exchange/) · [Project map](#project-map) · [Contributing](CONTRIBUTING.md)

> **Design phase** · The 20 project folders contain plans and example scenarios. The diagrams describe proposed behavior. Implementations, automated tests, animations and the interactive playground are still ahead.

## One order, two design questions

Imagine a buyer wants 75 shares at ₹500. Two sellers are already waiting at that price. The first has 60 shares and the second has 40.

```mermaid
flowchart TD
    A["Buy 75 at ₹500"] --> B{"Best ask within limit?"}
    B -->|Yes| C["Fill 60 from the first seller"]
    C --> D["Fill 15 from the second seller"]
    D --> E["Buyer filled · 25 still for sale"]
    B -->|No| F["Rest the unfilled buy order"]
```

**Low-level design** asks how to preserve arrival order at the same price. My [first sketch](01-Stock-Exchange/docs/low-level-design.md) gives each price its own queue.

**High-level design (HLD)** asks how two servers agree on which order arrived first. My [architecture proposal](01-Stock-Exchange/docs/high-level-design.md) gives each symbol one ordered stream of commands.

## How I'll build each project

```mermaid
flowchart TD
    A["Pick one real scenario"] --> B["Write the rules and edge cases"]
    B --> C["LLD · assign responsibilities"]
    C --> D["Walk through the object interactions"]
    D --> E["HLD · consider scale and failures"]
    E --> F["Implement and test the smallest version"]
    F --> G{"Does the trace match the example?"}
    G -->|No| B
    G -->|Yes| H["Publish the walkthrough and animation"]
```

I want readers to be able to pause an animation, see the state change and jump to the exact code that caused it. The [visualization plan](website/README.md) explains how I'll connect those views.

## Project map

Folder numbers are stable links. I'll start with the exchange and choose the next project as I learn.

| Project | LLD focus | HLD question or topic |
|---|---|---|
| [1. Stock Exchange](01-Stock-Exchange/) | OrderBook, MatchingEngine | Sequencing by symbol |
| [2. Railway Reservation](02-Railway-Reservation/) | Journey, SeatHold | Transactional reservations |
| [3. Elevator System](03-Elevator-System/) | Car, Dispatcher | Coordinating multiple cars |
| [4. Rate Limiter](04-Rate-Limiter/) | TokenBucket, Clock | Shared quotas |
| [5. Distributed Cache](05-Distributed-Cache/) | CacheEntry, EvictionPolicy | Partitioning and replication |
| [6. Ride Matching](06-Ride-Matching/) | Driver, RideOffer | Geospatial search |
| [7. Payment Gateway](07-Payment-Gateway/) | Payment, Attempt | Idempotent retries |
| [8. URL Shortener](08-URL-Shortener/) | ShortLink, AliasRegistry | Read caching |
| [9. Task Scheduler](09-Task-Scheduler/) | Job, RetryPolicy | Worker leases |
| [10. Cloud Simulator](10-Cloud-Simulator/) | Node, ScalingPolicy | Autoscaling |
| [11. Parking Lot](11-Parking-Lot/) | Spot, ParkingTicket | Inventory consistency |
| [12. Vending Machine](12-Vending-Machine/) | Selection, Credit | Inventory reconciliation |
| [13. Library Management](13-Library-Management/) | BookCopy, Loan | Catalog and circulation |
| [14. Chess Engine](14-Chess-Engine/) | Board, MoveValidator | Authoritative game state |
| [15. Notification System](15-Notification-System/) | Delivery, Channel | Queue fan-out |
| [16. Logging Framework](16-Logging-Framework/) | LogRecord, Sink | Backpressure |
| [17. Distributed Message Queue](17-Distributed-Message-Queue/) | Partition, ConsumerOffset | Consumer recovery |
| [18. Distributed File Storage](18-Distributed-File-Storage/) | Chunk, Manifest | Replica recovery |
| [19. API Gateway](19-API-Gateway/) | Route, CircuitBreaker | Service isolation |
| [20. Distributed Lock Service](20-Distributed-Lock-Service/) | Lease, FencingToken | Coordination under failure |

## Inside a project

Each project has a design brief, a **docs** folder for requirements and decisions, **diagrams** for interactions, and **animations** for planned replays. **src**, **tests** and **benchmarks** reserve space for the implementation and its evidence.

Across projects I'll keep [design patterns](design-patterns/), [system design concepts](system-design-concepts/), [shared tools](shared/), and [visual assets](assets/) in one place. See the [design review checklist](docs/review.md) for how I'll evaluate each project.

## License

[MIT License](LICENSE) · Harshit Singh
