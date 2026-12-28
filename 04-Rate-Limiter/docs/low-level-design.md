# Rate Limiter · LLD brief

Explore the boundary between `TokenBucket` and `Clock`. Which one owns the state needed to answer the following question?

What happens when a burst empties the bucket?

Walk through the [acceptance scenario](requirements.md) before committing to an interface. Record the invariant, who enforces it and the cost of the main operation.
