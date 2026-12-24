# PDC Lab 6: Client-Server and Peer-to-Peer

```bash
./run.sh
```

Needs g++, nc and Docker (for the ThreadSanitizer run). Outputs are written to `results/`.

## Part A: key-value server

`nc` session (`PUT name ali`, `GET name`, `DELETE name`, `GET name`, `HELLO`) replied `OK`, `ali`, `OK`, `NOT_FOUND`, `ERROR unknown command`.

Load test: 50 concurrent clients, 20000 requests each run.

| Build | Run 1 | Run 2 | Run 3 |
|---|---|---|---|
| with mutex | 20000 correct | 20000 correct | 20000 correct |
| without mutex | 19998 correct, 2 failed | 20000 correct | 20000 correct |

Median throughput with the mutex: about 229000 requests/s.

**What breaks without the mutex:** all client threads read and change the same `std::map`. An insert can rebalance the tree while another thread is walking it, which gives wrong or missing values, lost updates or a crash. The failures are not deterministic: the server survived all three runs and only one run returned wrong answers. ThreadSanitizer reports 18 data races on the same code (`results/tsan.txt`).

## Part B: Chord

`lookup(3)` from node 9 visits **9, 28, 1, 4**. The full hop table for all (start node, key) pairs is in `results/chord.txt`.

Maximum is **4 hops**, average 2.20, and log2(9) = 3.17. Each finger jump at least halves the remaining distance on the ring, so lookups grow as O(log N). The maximum is about log2(N) rounded up.

## Part C: flooding and random walk

1000 nodes, average degree 5, item on 10 nodes, 200 starts, 3 seeds.

| Seed | Flooding hops | Flooding messages | Random walk steps (= messages) |
|---|---:|---:|---:|
| 1 | 3.10 | 327.1 | 135.4 |
| 2 | 2.94 | 250.5 | 110.2 |
| 3 | 2.74 | 198.4 | 116.4 |
| **median** | **2.94** | **250.5** | **116.4** |

N / r = 100. The random walk is a little above that because it often steps back onto nodes it has already visited, and it lands on high-degree nodes more often than others. Flooding finds the item in about 3 hops but sends about twice as many messages as the walk.
