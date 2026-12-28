# Cloud Simulator · Proposed HLD

[Overview](../README.md) · [Requirements](requirements.md) · [LLD](low-level-design.md)

## Autoscaling

```mermaid
flowchart TD
    I["Scenario editor"] --> S["Simulation clock"]
    S --> D[("Ordered event queue")]
    S --> W["Metrics view"]
```

Arrows show dependencies. These components can share one process for the first exercise.

**Failure to test** · Tie-break simultaneous events by sequence number. Replaying the same seed should reproduce the same graph.

**Expected behavior** · Simulate a brief load spike shorter than the scale-out window. Keep capacity unchanged.
