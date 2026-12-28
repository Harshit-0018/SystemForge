# Logging Framework · LLD brief

Explore the boundary between `LogRecord` and `Sink`. Which one owns the state needed to answer the following question?

What happens when a sink falls behind?

Walk through the [acceptance scenario](requirements.md) before committing to an interface. Record the invariant, who enforces it and the cost of the main operation.
