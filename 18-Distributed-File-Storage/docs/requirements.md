# Distributed File Storage requirements

Can a reader recover a missing chunk?

## First acceptance scenario

Remove one replica. Reassemble the original bytes using another replica.

Capture the initial state, the ordered inputs and the final state. Check both the visible result and any state that must stay unchanged.
