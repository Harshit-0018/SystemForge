# Distributed File Storage · LLD brief

Explore the boundary between `Chunk` and `Manifest`. Which one owns the state needed to answer the following question?

Can a reader recover a missing chunk?

Walk through the [acceptance scenario](requirements.md) before committing to an interface. Record the invariant, who enforces it and the cost of the main operation.
