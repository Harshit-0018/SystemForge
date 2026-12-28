# Task Scheduler · LLD brief

Explore the boundary between `Job` and `RetryPolicy`. Which one owns the state needed to answer the following question?

Who runs a job after a worker stops responding?

Walk through the [acceptance scenario](requirements.md) before committing to an interface. Record the invariant, who enforces it and the cost of the main operation.
