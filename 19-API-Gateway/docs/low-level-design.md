# API Gateway · LLD brief

Explore the boundary between `Route` and `CircuitBreaker`. Which one owns the state needed to answer the following question?

Can one unhealthy service slow down unrelated routes?

Walk through the [acceptance scenario](requirements.md) before committing to an interface. Record the invariant, who enforces it and the cost of the main operation.
