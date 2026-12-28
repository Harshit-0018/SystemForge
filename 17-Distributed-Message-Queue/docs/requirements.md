# Distributed Message Queue requirements

What happens after a crash before acknowledgement?

## First acceptance scenario

Restart a consumer before committing its offset. Redeliver the uncommitted message.

Capture the initial state, the ordered inputs and the final state. Check both the visible result and any state that must stay unchanged.
