# Cloud Simulator · Proposed LLD

[Overview](../README.md) · [Requirements](requirements.md) · [HLD](high-level-design.md)

## How do we avoid unnecessary scaling?

Update utilization on virtual ticks. Reset the scale-out timer when load falls below threshold.

```mermaid
classDiagram
    class Simulator {
        +advance()
    }
    class ScalingPolicy {
        +evaluate()
    }
    class Node {
        +applyLoad()
    }
    Simulator --> ScalingPolicy : uses
    Simulator --> Node : uses
```

**Acceptance check** · Simulate a brief load spike shorter than the scale-out window. Keep capacity unchanged.
