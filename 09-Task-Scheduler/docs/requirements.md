# Task Scheduler requirements

Who runs a job after a worker stops responding?

## First acceptance scenario

Expire a lease and reassign the job. Reject completion from the stale worker.

Capture the initial state, the ordered inputs and the final state. Check both the visible result and any state that must stay unchanged.
