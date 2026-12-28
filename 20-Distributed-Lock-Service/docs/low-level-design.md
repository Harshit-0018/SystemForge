# Distributed Lock Service · LLD brief

Explore the boundary between `Lease` and `FencingToken`. Which one owns the state needed to answer the following question?

Can a paused owner overwrite newer work?

Walk through the [acceptance scenario](requirements.md) before committing to an interface. Record the invariant, who enforces it and the cost of the main operation.
