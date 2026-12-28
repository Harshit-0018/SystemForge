# Distributed Cache requirements

Which keys move when a node joins?

## First acceptance scenario

Add one node to a consistent hash ring and check that keys outside its new range stay put.

Capture the initial state, the ordered inputs and the final state. Check both the visible result and any state that must stay unchanged.
