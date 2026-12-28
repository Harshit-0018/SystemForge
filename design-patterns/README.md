# Design patterns

Start with the [rate limiter](../04-Rate-Limiter/). If a caller needs to choose between a token bucket and a sliding window, compare a Strategy interface with a simple function. Record which parts of the caller change when a second algorithm is added.
