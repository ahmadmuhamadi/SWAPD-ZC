# PDC Lab 3: Scheduling and Thread Pools

Workload: a 2000x2000 Mandelbrot image with MAX_ITER = 2000. Rows near the middle of the image fall inside the set and run all 2000 iterations per pixel. Rows near the top and bottom escape after a few iterations. That makes the cost per row very uneven.

```bash
g++ -O2 -fopenmp -std=c++17 lab3.cpp -o lab3
./lab3
```

Results below are from a 12-thread machine.

## Task 1: Time of each schedule

| Schedule   | Time (ms) | Speedup |
|------------|----------:|--------:|
| serial     | 4275.8    | 1.00x   |
| static     | 1085.8    | 3.94x   |
| static,16  | 460.3     | 9.29x   |
| dynamic,1  | 413.5     | 10.34x  |
| dynamic,16 | 405.4     | 10.55x  |
| guided     | 643.0     | 6.65x   |

**Best: `dynamic,16`, with `dynamic,1` close behind.**

- `static` is the worst. Each thread gets one block of 167 rows. The two middle threads get almost all the expensive rows, and the total time equals the time of the slowest thread.
- `static,16` is much better. Dealing 16-row chunks round-robin spreads the expensive middle rows across every thread, even though the split is still fixed upfront.
- `dynamic,1` balances best, but each row costs one trip to the shared counter, so it has the highest overhead.
- `dynamic,16` keeps the balance and needs 16 times fewer trips, so it is the fastest.
- `guided` hands out large chunks first (remaining rows / threads, so about 167 rows, then shrinking). When the loop reaches the expensive middle rows, about 1200 rows are left, so chunks are still about 100 rows. A thread that gets one of those chunks takes far longer than the others. Guided works best when the cost is uniform or grows toward the end of the loop. It is a poor fit when the cost peaks in the middle.

## Task 2: Iterations per thread

| Thread | static: rows | static: iterations | dynamic,1: rows | dynamic,1: iterations |
|-------:|-----:|------------:|-----:|------------:|
| 0  | 167 | 628,078     | 167 | 110,012,076 |
| 1  | 167 | 1,007,328   | 164 | 117,114,807 |
| 2  | 167 | 15,715,578  | 161 | 108,950,693 |
| 3  | 167 | 101,707,845 | 177 | 120,134,677 |
| 4  | 167 | 223,100,471 | 162 | 112,181,478 |
| 5  | 167 | 342,547,976 | 178 | 117,480,214 |
| 6  | 167 | 339,879,924 | 179 | 119,930,505 |
| 7  | 167 | 221,607,989 | 152 | 100,958,863 |
| 8  | 166 | 98,884,261  | 169 | 117,486,379 |
| 9  | 166 | 15,159,054  | 166 | 110,784,015 |
| 10 | 166 | 1,000,254   | 162 | 115,155,033 |
| 11 | 166 | 624,530     | 163 | 111,674,548 |
| **max / avg** | | **3.02** | | **1.06** |
| **max / min** | | **548** | | **1.19** |

**The imbalance:** under `static` every thread gets the same number of rows, but the work is very different. Threads 5 and 6 do about 25% of the total each, while threads 0 and 11 do almost none. The busiest thread does 3 times the average and 548 times the least busy one, so most threads sit idle while threads 5 and 6 finish.

Under `dynamic,1` the row counts differ (152 to 179), but the iterations are almost equal (about 8% each, max/avg 1.06). Threads that drew cheap rows simply took more of them.

## Task 3: Thread pool granularity

| Rows per task | Tasks | Time (ms) |
|--------------:|------:|----------:|
| 1   | 2000 | 411.1 |
| 16  | 125  | 405.9 |
| 100 | 20   | 682.7 |

**Best granularity: 16 rows.**

- **1 row:** the balance is perfect, but every task needs a lock, a push, a `notify_one` and a `std::function` call. Here each row is expensive enough that this overhead stays small, so it comes close to 16.
- **16 rows:** 125 tasks is about 10 per thread, which is enough to balance the load, and the queue overhead is 16 times smaller. It is the fastest.
- **100 rows:** only 20 tasks for 12 threads. The few tasks that cover the middle of the image are very expensive. Once the queue is empty, the other threads have nothing to do and wait for those tasks. This one is the slowest.

The rule: use tasks small enough to give several per thread, and large enough that the queue overhead does not matter. This is the same trade-off as `dynamic,1` against `dynamic,16`, and the timings match: the pool at 1 and 16 rows (411 / 406 ms) is about the same as `dynamic,1` and `dynamic,16` (414 / 405 ms).
