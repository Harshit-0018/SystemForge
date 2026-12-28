# Rate Limiter requirements

What happens when a burst empties the bucket?

## First acceptance scenario

Use both tokens, deny the third request, then admit one after one refill interval.

Capture the initial state, the ordered inputs and the final state. Check both the visible result and any state that must stay unchanged.
