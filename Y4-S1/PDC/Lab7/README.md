# PDC Lab 7: Message Passing and RPC

```bash
./run.sh
```

Needs Docker and python3. MPI and both RPC programs run in containers. Outputs are written to `results/`.

## Blocking ping-pong

100 round trips per size, median of 3 runs, two ranks on one machine.

| Doubles | Bytes | Round trip (us) |
|---:|---:|---:|
| 16 | 128 | 1.03 |
| 1K | 8192 | 9.81 |
| 64K | 524288 | 137.84 |
| 1M | 8388608 | 2338.72 |

![round-trip time against message size](results/pingpong.svg)

The smallest message costs about 1 us, which is latency. From 64K doubles up, time grows in proportion to size (16 times the bytes, about 17 times the time), which is bandwidth. The estimated crossover is a few KB.

## Non-blocking and overlap

8 MB message, median of 3 runs. Hidden = communication + computation - overlapped.

| Transport | Communication (ms) | Hidden, Waitall only (ms) | Hidden, with Testall (ms) |
|---|---:|---:|---:|
| shared memory | 1.90 | -0.32 | -0.33 |
| TCP loopback | 5.14 | -0.28 | 0.53 (about 10% of communication) |

On shared memory **no communication time was hidden**. The CPU does the copy itself, so it competes with the computation, and large messages only progress inside MPI calls. The negative values mean overlapping was slightly slower than doing the two one after the other. Over TCP, calling `MPI_Testall` during the computation hid a small part, but the runs vary a lot (-0.60 to 1.05 ms). A real network card that moves data without the CPU would be needed to see a large overlap.

## RPC

Server and client ran in two containers on one Docker network (`results/rpc.txt`): `add(2, 3) = 5`, `add(-10, 4) = -6`, `greet = hello world`.

| Failure | Client result |
|---|---|
| server killed during the call | `RpcError: connection closed, no reply` |
| server alive but slower than the 3 s timeout | `RpcError: timeout waiting for reply` |

**Which transparency RPC cannot provide: failure transparency.** A local call either returns or the whole program dies. A remote call can fail on its own, and after a timeout the client cannot know whether the server ran the procedure, is still running it or never got it. In the second test the server had received `add(2, 3)` when the client gave up. Retrying is only safe for idempotent procedures.
