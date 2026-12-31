# mini-backtester-cc

A small C++20 backtester I built to learn the ideas behind a distributed backtesting system.

## What it does
- **Simulator:** runs a buy/sell threshold strategy one event at a time. Orders fill on the next event, buying at the ask and selling at the bid.
- **Time-window queries:** finds events in `[start, end)` and skips blocks using their min and max timestamps. Checked against a linear scan on 10,000 random cases.
- **Parallel sweep:** runs many strategy variants on worker threads fed by a bounded queue. Every result matches the same variant run alone.

## Build and test
```
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```
Needs CMake 3.25+ and a C++20 compiler.

## Timings
1,000 variants, synthetic events, release build, on Intel(R) Core(TM) i7-14650HX with 24 hardware threads under WSL.

200,000 events per variant, median of 5 runs:

| Workers | Time | Speedup |
| --- | --- | --- |
| 1 | 228.4 ms | 1.0x |
| 2 | 116.2 ms | 2.0x |
| 4 | 62.7 ms | 3.6x |
| 8 | 36.6 ms | 6.2x |

Smaller jobs gain less from threads:

| Events per variant | 1 worker | 8 workers | Speedup |
| --- | --- | --- | --- |
| 10,000 (1 run) | 21.0 ms | 22.1 ms | 0.9x |
| 20,000 (1 run) | 33.7 ms | 9.9 ms | 3.4x |
| 200,000 (median of 5) | 228.4 ms | 36.6 ms | 6.2x |

My best explanation is queue overhead: locking and waking threads costs about the same per job, so it matters more when jobs are small.

## Limits
One share per order, one strategy, no fees, and all data in memory.

## What I would add next
Reading events from a compressed binary file, and pausing and resuming a run.

## AI help
I wrote the code in `src/` and `include/` with reviews them from an AI assistant. It also wrote most of the tests. I ran the tests and timings myself.
