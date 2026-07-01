# 13 — Delta Cycles

**Goal:** see the difference between writing an `sc_signal` and observing the
new value after the next delta cycle.

Implement `DeltaProbe` in `solution.h`. It has no ports. The test starts the
simulation and expects one `SC_THREAD` to:

1. write `7` to an internal `sc_signal<int>`;
2. record the value read immediately after the write in `before_delta`;
3. `wait(SC_ZERO_TIME)`;
4. record the value after the delta update in `after_delta`;
5. write `9`, record `after_second_write` immediately, wait another delta, and
   record `after_second_delta`.

The immediate reads should still see the old committed signal value.

## Concepts
- `sc_signal::write()` schedules an update; it does not change the readable
  value inside the same evaluation phase.
- `wait(SC_ZERO_TIME)` advances by one delta cycle without advancing simulation
  time.
- Delta cycles are why combinational chains settle even when time does not move.

## Run
```
./check.sh 13
```
