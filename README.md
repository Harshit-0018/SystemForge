# SystemForge

I'm Harshit, and I'm learning system design with a focus on low-level design (LLD). SystemForge is where I'm building a collection of open-source projects in one repository, one design problem at a time.

I want to understand what happens between a requirement and a working system. If two people try to book the same seat, which object decides who gets it? What changes when the requests reach two different servers? Each project starts with a question like that and connects the class design to the wider architecture.

[Run Parking Lot](11-Parking-Lot/#run-locally) · [My Plans](#my-plans) · [Project map](#project-map) · [Exchange walkthrough](#one-order-two-design-questions) · [Contributing](CONTRIBUTING.md)

## First implementation · Parking Lot

[Parking Lot](11-Parking-Lot/) is the first of 20 projects with runnable C++20 code. Nine tests cover the design, including eight gates competing for one spot. The other 19 projects are design studies.

![Parking demo with code and output showing two cars competing for P7](11-Parking-Lot/animations/scenario.svg)

[Run the demo](11-Parking-Lot/#run-locally) · [Read the C++](11-Parking-Lot/src/parking.hpp) · [Review the tests](11-Parking-Lot/tests/parking_test.cpp)

The parking replay follows a recorded example. The other animations illustrate proposed behavior.

## My Plans

I'm learning system design through Striver's TUF+, and right now I'm spending most of my time on LLD. After each lesson, I want to close my notes, pick a problem from SystemForge and see if I can design a solution on my own.

For example, when I study the State pattern, I'll try it in the [vending machine](12-Vending-Machine/). What should happen if someone presses cancel twice after paying ₹20? I'll write a test for that case and compare the design with a simpler version that uses conditionals. I want to be able to explain which version I'd keep and why.

- **Build one project at a time.** I started with the [Parking Lot](11-Parking-Lot/) to practice object ownership, pricing strategies and concurrency. I'll build up to the [stock exchange matching engine](01-Stock-Exchange/).
- **Connect LLD to HLD.** Once the engine works locally, I'll explore how to preserve order priority when requests arrive through different servers.
- **Share what I learn.** I'll document mistakes and design changes in public. Eventually, I want anyone to be able to step through a real execution, see which objects changed and jump to the code behind each step.

## One order, two design questions

![Buy 75 at ₹500. The first seller fills 60, the second fills 15 and has 25 left.](01-Stock-Exchange/animations/scenario.svg)

Two sellers offer 60 and 40 shares at ₹500, in that order. A buyer wants 75. The first seller fills 60, leaving 15 for the second seller to fill. The second seller keeps the remaining 25 shares at the front of the queue.

### Low-level design

**Which object preserves priority?** Each price level owns a queue. The matching engine always takes the oldest order at the best eligible price. [Read the matching rules](01-Stock-Exchange/docs/low-level-design.md).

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

### High-level design

**What if orders reach different gateways?** A sequencer orders commands for each symbol. One writer applies them to the book. [Explore failure recovery](01-Stock-Exchange/docs/high-level-design.md) or [trace both fills](01-Stock-Exchange/diagrams/).

```mermaid
flowchart TD
    A["Gateway A"] --> S["Sequence commands by symbol"]
    B["Gateway B"] --> S
    S --> L[("Ordered command log")]
    L --> M["Single active writer per symbol"]
    M --> O["In-memory order book"]
    M --> E["Fill events"]
    E --> V["Market data view"]
    E --> H["Trade history"]
    L -.-> R["Replay after restart"]
    R -.-> M
```

<details>
<summary>Explore the wider trading platform from risk checks to settlement</summary>

This wider view adds intake, risk checks and consumers to the matching design. The exchange exercise ends at the fill event. The rest is a possible extension for studying distributed systems.

```mermaid
flowchart TD
    T["Trading clients"] --> L["Load balancer"]
    L --> A["API gateway"]
    A --> O["Order service"]
    O --> R["Risk checks and reservations"]
    R --> M["Sequenced matching engine"]
    M --> E["Fill event stream"]
    E --> P["Portfolio projection"]
    E --> D["Market data"]
    E --> S["Settlement worker"]
    P --> DB[("PostgreSQL")]
    S --> DB
    D --> C[("Redis cache")]
    D --> W["WebSocket fan-out"]
    W --> T
```

Market data may lag behind the book. It must never decide whether an order can trade. Each consumer tracks its own progress so a slow client cannot hold up matching.

</details>

## Project map

Start with Level 1 for class design. The folder numbers stay fixed as the learning order evolves.

### Level 1 — Object-Oriented Design

| Project | Object interaction | Design views |
|---|---|---|
| [Parking Lot](11-Parking-Lot/) · [C++20](11-Parking-Lot/src/) | [Two cars request one spot](11-Parking-Lot/diagrams/) | [LLD](11-Parking-Lot/docs/low-level-design.md) · [HLD](11-Parking-Lot/docs/high-level-design.md) |
| [Elevator System](03-Elevator-System/) | [Car A enters maintenance](03-Elevator-System/diagrams/) | [LLD](03-Elevator-System/docs/low-level-design.md) · [HLD](03-Elevator-System/docs/high-level-design.md) |
| [Vending Machine](12-Vending-Machine/) | [Cancel a funded selection](12-Vending-Machine/diagrams/) | [LLD](12-Vending-Machine/docs/low-level-design.md) · [HLD](12-Vending-Machine/docs/high-level-design.md) |
| [Library Management](13-Library-Management/) | [Check out copy C1](13-Library-Management/diagrams/) | [LLD](13-Library-Management/docs/low-level-design.md) · [HLD](13-Library-Management/docs/high-level-design.md) |
| [Chess Engine](14-Chess-Engine/) | [Move a pinned piece](14-Chess-Engine/diagrams/) | [LLD](14-Chess-Engine/docs/low-level-design.md) · [HLD](14-Chess-Engine/docs/high-level-design.md) |

<details>
<summary>Watch all five object interactions and explore their class diagrams</summary>

#### Parking Lot

The service checks for duplicate plates and assigns the bay under one lock. [Follow both gates](11-Parking-Lot/diagrams/) or [run the concurrency tests](11-Parking-Lot/tests/parking_test.cpp).

```mermaid
classDiagram
    class ParkingService {
        +admit()
        +available()
        +quote()
        +pay_and_exit()
    }
    class Bay {
        active
    }
    class Spot {
        floor
        id
        size
    }
    class ParkingTicket {
        id
        plate
        vehicle
        entered
        entry_gate
    }
    ParkingService "1" *-- "*" Bay
    Bay *-- Spot
    Bay "1" *-- "0..1" ParkingTicket
    ParkingService ..> HourlyRate : calculates fee
    ParkingService ..> Receipt : returns
    Receipt *-- ParkingTicket : snapshot
```

#### Elevator System

![Hall call → A offline → B selected → Stop queued](03-Elevator-System/animations/scenario.svg)

A car in maintenance must be skipped even when it is closest.

```mermaid
classDiagram
    class GroupController {
        +assign()
    }
    class Dispatcher {
        +rank()
    }
    class Car {
        +acceptStop()
    }
    GroupController --> Dispatcher : ranks
    GroupController --> Car : uses
    Dispatcher ..> Car : checks mode
```

#### Vending Machine

![₹20 paid → Cancel → ₹20 returned → Stock intact](12-Vending-Machine/animations/scenario.svg)

Cancel a funded selection before dispensing. Refund once and keep stock unchanged.

```mermaid
classDiagram
    class Machine {
        +cancel()
    }
    class Selection {
        +clear()
    }
    class Credit {
        +refund()
    }
    Machine --> Selection : clears
    Machine --> Credit : uses
```

#### Library Management

![Two copies → Borrow C1 → C1 on loan → C2 available](13-Library-Management/animations/scenario.svg)

Lend one of two copies. The second stays available.

```mermaid
classDiagram
    class Circulation {
        +checkout()
    }
    class BookCopy {
        +markLoaned()
    }
    class Loan {
        +returnCopy()
    }
    Circulation --> BookCopy : updates
    Circulation --> Loan : uses
    Loan --> BookCopy : identifies
```

#### Chess Engine

![Pinned piece → Try move → King exposed → Move denied](14-Chess-Engine/animations/scenario.svg)

Reject a pinned piece move that exposes the king. Preserve the original board.

```mermaid
classDiagram
    class Game {
        +tryMove()
    }
    class MoveValidator {
        +isLegal()
    }
    class Board {
        +simulate()
    }
    Game --> MoveValidator : consults
    Game --> Board : prepares
    MoveValidator ..> Board : inspects
```

</details>

### Level 2 — Backend Engineering

| Project | Design question | Design views |
|---|---|---|
| [URL Shortener](08-URL-Shortener/) | What happens when two links request the same alias? | [LLD](08-URL-Shortener/docs/low-level-design.md) · [HLD](08-URL-Shortener/docs/high-level-design.md) |
| [Rate Limiter](04-Rate-Limiter/) | What happens when a burst empties the bucket? | [LLD](04-Rate-Limiter/docs/low-level-design.md) · [HLD](04-Rate-Limiter/docs/high-level-design.md) |
| [Notification System](15-Notification-System/) | How should a failed channel retry? | [LLD](15-Notification-System/docs/low-level-design.md) · [HLD](15-Notification-System/docs/high-level-design.md) |
| [Task Scheduler](09-Task-Scheduler/) | Who runs a job after a worker stops responding? | [LLD](09-Task-Scheduler/docs/low-level-design.md) · [HLD](09-Task-Scheduler/docs/high-level-design.md) |
| [Logging Framework](16-Logging-Framework/) | What happens when a sink falls behind? | [LLD](16-Logging-Framework/docs/low-level-design.md) · [HLD](16-Logging-Framework/docs/high-level-design.md) |

### Level 3 — Real-World Systems

| Project | Design question | Design views |
|---|---|---|
| [Stock Exchange](01-Stock-Exchange/) | Two sellers offer the same price. Who gets filled first? | [LLD](01-Stock-Exchange/docs/low-level-design.md) · [HLD](01-Stock-Exchange/docs/high-level-design.md) |
| [Railway Reservation](02-Railway-Reservation/) | Can two passengers share a seat on different legs? | [LLD](02-Railway-Reservation/docs/low-level-design.md) · [HLD](02-Railway-Reservation/docs/high-level-design.md) |
| [Ride Matching](06-Ride-Matching/) | Can two riders claim the same driver? | [LLD](06-Ride-Matching/docs/low-level-design.md) · [HLD](06-Ride-Matching/docs/high-level-design.md) |
| [Payment Gateway](07-Payment-Gateway/) | What if the client retries after a timeout? | [LLD](07-Payment-Gateway/docs/low-level-design.md) · [HLD](07-Payment-Gateway/docs/high-level-design.md) |

### Level 4 — Distributed Systems

| Project | Design question | Design views |
|---|---|---|
| [Distributed Cache](05-Distributed-Cache/) | Which keys move when a node joins? | [LLD](05-Distributed-Cache/docs/low-level-design.md) · [HLD](05-Distributed-Cache/docs/high-level-design.md) |
| [Distributed Message Queue](17-Distributed-Message-Queue/) | What happens after a crash before acknowledgement? | [LLD](17-Distributed-Message-Queue/docs/low-level-design.md) · [HLD](17-Distributed-Message-Queue/docs/high-level-design.md) |
| [Distributed File Storage](18-Distributed-File-Storage/) | Can a reader recover a missing chunk? | [LLD](18-Distributed-File-Storage/docs/low-level-design.md) · [HLD](18-Distributed-File-Storage/docs/high-level-design.md) |
| [API Gateway](19-API-Gateway/) | Can one unhealthy service slow down unrelated routes? | [LLD](19-API-Gateway/docs/low-level-design.md) · [HLD](19-API-Gateway/docs/high-level-design.md) |
| [Cloud Simulator](10-Cloud-Simulator/) | How do we avoid unnecessary scaling? | [LLD](10-Cloud-Simulator/docs/low-level-design.md) · [HLD](10-Cloud-Simulator/docs/high-level-design.md) |
| [Distributed Lock Service](20-Distributed-Lock-Service/) | Can a paused owner overwrite newer work? | [LLD](20-Distributed-Lock-Service/docs/low-level-design.md) · [HLD](20-Distributed-Lock-Service/docs/high-level-design.md) |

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

## Inside a project

Each project has a design brief, a **docs** folder for requirements and decisions, **diagrams** for interactions, and **animations** for planned replays. Look in **src** and **tests** for working examples as they are added. **benchmarks** is reserved for future measurements.

Across projects I'll keep [design patterns](design-patterns/), [system design concepts](system-design-concepts/), [shared tools](shared/), and [visual assets](assets/) in one place. See the [design review checklist](docs/review.md) for how I'll evaluate each project.

## License

[MIT License](LICENSE) · Harshit Singh
