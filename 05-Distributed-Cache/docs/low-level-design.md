# Distributed Cache · LLD brief

Explore the boundary between `CacheEntry` and `EvictionPolicy`. Which one owns the state needed to answer the following question?

Which keys move when a node joins?

Walk through the [acceptance scenario](requirements.md) before committing to an interface. Record the invariant, who enforces it and the cost of the main operation.
