# PDC Lab 8: Replication and Consistency

```bash
./run.sh
```

The output of all four experiments is in `results/output.txt`. Counts change a little between runs.

## Anomalies without and with the fix

| Experiment | Anomaly | Without fix | With fix |
|---|---|---|---|
| 1 | stale reads | 98 of 100 | no fix in this experiment |
| 2 | monotonic reads violations | 1182 of 2000 | 0 (1764 retries, 2.38 ms waiting) |
| 3 | read-your-writes violations | 198 of 200 | 0 (398 retries, 0.48 ms waiting) |
| 4 | replica logs differ | yes | no (135 held back) |

## Cost of each fix

| Fix | Latency and waiting | Extra messages |
|---|---|---|
| monotonic reads | reads retry until a replica is new enough | one extra read per retry |
| read-your-writes | the first read after a write often waits for delivery | one extra read per retry |
| sequencer | every write asks for a number, and replicas hold early arrivals | 250 messages instead of 150 for 50 writes |

This is the speed against consistency trade-off: eventual consistency answers at once from any replica but may be old. Client-centric guarantees pay only when a client would see something older than it already saw. Sequential consistency pays on every write and depends on the sequencer being reachable.

## Applications

- Eventual consistency is acceptable for a like counter on a social media post. A count that is a few seconds old harms nobody.
- It is not acceptable for a bank balance used to approve withdrawals. Two replicas with old balances could both approve spending the same money.
