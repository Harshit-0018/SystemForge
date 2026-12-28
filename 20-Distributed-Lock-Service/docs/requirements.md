# Distributed Lock Service requirements

Can a paused owner overwrite newer work?

## First acceptance scenario

Grant a new lease after expiry. Reject writes using an older fencing token.

Capture the initial state, the ordered inputs and the final state. Check both the visible result and any state that must stay unchanged.
