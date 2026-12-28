# Logging Framework requirements

What happens when a sink falls behind?

## First acceptance scenario

Fill a bounded queue under a drop-newest policy. Count each discarded record.

Capture the initial state, the ordered inputs and the final state. Check both the visible result and any state that must stay unchanged.
