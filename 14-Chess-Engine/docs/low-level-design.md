# Chess Engine · LLD brief

Explore the boundary between `Board` and `MoveValidator`. Which one owns the state needed to answer the following question?

Can a legal piece movement leave its king in check?

Walk through the [acceptance scenario](requirements.md) before committing to an interface. Record the invariant, who enforces it and the cost of the main operation.
