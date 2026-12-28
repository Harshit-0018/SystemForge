# Walkthrough · one buyer, two sellers

Both sellers are resting at ₹500. S1 arrived before S2.

```mermaid
sequenceDiagram
    participant B as Buyer
    participant M as Matching engine
    participant Q as Ask queue at ₹500
    B->>M: Buy 75 at ₹500
    M->>Q: Read first seller
    Q-->>M: S1 has 60
    M->>Q: Remove S1 after filling 60
    M-->>B: 60 filled, 15 remaining
    M->>Q: Read next seller
    Q-->>M: S2 has 40
    M->>Q: Reduce S2 to 25
    M-->>B: 15 filled, order complete
```

| Step | Buyer remaining | S1 | S2 | Total traded |
|---|---:|---:|---:|---:|
| Submission | 75 | 60 | 40 | 0 |
| First fill | 15 | 0 | 40 | 60 |
| Second fill | 0 | 0 | 25 | 75 |

The remaining 25 shares keep S2's original priority. [Review the object model](../docs/low-level-design.md).
