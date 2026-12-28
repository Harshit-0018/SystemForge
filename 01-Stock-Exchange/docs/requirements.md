# Stock Exchange requirements

Two sellers offer the same price. Who gets filled first?

## First acceptance scenario

An earlier sell order for 60 and a later one for 40 meet a buy for 75. Fill 60 then 15.

Capture the initial state, the ordered inputs and the final state. Check both the visible result and any state that must stay unchanged.

## First boundary

One simulated symbol, limit orders only, unique order IDs and positive integer quantities. Reject invalid inputs without changing the book. Keep unmatched quantities available for later orders. Exclude payments, settlement and real trading.

| Input | Expected outcome |
|---|---|
| Buy at ₹499 against an ask of ₹500 | No fill, both orders rest |
| Buy at ₹501 against one share at ₹500 | Execute one share at the resting ₹500 price |
| S2 has 25 left when S3 joins at the same price | S2 keeps priority |
| Buy with zero quantity | Reject and preserve the book |
