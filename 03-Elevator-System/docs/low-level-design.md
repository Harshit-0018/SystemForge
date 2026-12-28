# Elevator System · Proposed LLD

[Overview](../README.md) · [Requirements](requirements.md) · [HLD](high-level-design.md)

## Which car should take a hall call?

The dispatcher ranks eligible cars by direction and distance. Each car checks its own mode before accepting a stop.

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

**Acceptance check** · A car in maintenance must be skipped even when it is closest.

[Follow the interaction](../diagrams/)
