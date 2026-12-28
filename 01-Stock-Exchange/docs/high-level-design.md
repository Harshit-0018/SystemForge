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

## Proposed trading platform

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
