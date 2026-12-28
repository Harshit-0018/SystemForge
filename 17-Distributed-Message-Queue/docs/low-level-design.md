# Distributed Message Queue · LLD brief

Explore the boundary between `Partition` and `ConsumerOffset`. Which one owns the state needed to answer the following question?

What happens after a crash before acknowledgement?

Walk through the [acceptance scenario](requirements.md) before committing to an interface. Record the invariant, who enforces it and the cost of the main operation.
