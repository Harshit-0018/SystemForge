# Chess Engine requirements

Can a legal piece movement leave its king in check?

## First acceptance scenario

Reject a pinned piece move that exposes the king. Preserve the original board.

Capture the initial state, the ordered inputs and the final state. Check both the visible result and any state that must stay unchanged.
