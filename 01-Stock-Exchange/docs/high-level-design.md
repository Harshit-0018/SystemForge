# How do two gateways agree on order?

[Exchange overview](../README.md) · [Object model](low-level-design.md)

For the first exercise, run one book in one process. The diagram explores a later deployment with multiple intake points.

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

The sequencer assigns priority. Client timestamps cannot settle ties across gateways. Different symbols can run independently, but one busy symbol can still bottleneck its writer.

## Failure to investigate

Suppose the writer emits the first fill and stops before the second. Recover from a known position, replay commands in order and compare the result with a clean run. Give each fill a stable identity derived from symbol, command sequence and fill index so downstream views can ignore duplicates.

Before distributing the engine, decide how to fence a stale writer and when a submission can be acknowledged. Replay alone does not resolve either question.
