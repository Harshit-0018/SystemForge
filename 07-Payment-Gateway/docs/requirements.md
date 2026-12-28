# Payment Gateway requirements

What if the client retries after a timeout?

## First acceptance scenario

Repeat a successful request with the same key and payload. Return the same payment ID.

Capture the initial state, the ordered inputs and the final state. Check both the visible result and any state that must stay unchanged.
