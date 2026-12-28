# Railway Reservation · Proposed HLD

[Overview](../README.md) · [Requirements](requirements.md) · [LLD](low-level-design.md)

## Transactional reservations

```mermaid
flowchart TD
    I["Booking API"] --> S["Seat inventory by train and date"]
    S --> D[("Hold and segment ledger")]
    S --> W["Expiry worker"]
```

Arrows show dependencies. These components can share one process for the first exercise.

**Failure to test** · Recheck the expiry and hold owner inside the confirmation transaction.

**Expected behavior** · Accept A–B and B–C on one seat. Reject an overlapping A–C booking.
