# Vending Machine · Proposed LLD

[Overview](../README.md) · [Requirements](requirements.md) · [HLD](high-level-design.md)

## When should the machine return credit?

Only a funded selection can transition to refund pending. Record the refund amount before clearing the selection.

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

**Acceptance check** · Cancel a funded selection before dispensing. Refund once and keep stock unchanged.

[Follow the interaction](../diagrams/)
