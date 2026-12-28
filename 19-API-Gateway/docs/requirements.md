# API Gateway requirements

Can one unhealthy service slow down unrelated routes?

## First acceptance scenario

Open the breaker for one upstream. Keep a healthy route available.

Capture the initial state, the ordered inputs and the final state. Check both the visible result and any state that must stay unchanged.
