# 02 — Simulation Time & `wait`

**Goal:** understand the simulation clock and how `SC_THREAD` suspends.

Implement a module `Pulser` in `solution.h` with:

- a **public** member `int ticks = 0;`
- one `SC_THREAD` that loops forever, and on every loop iteration **first**
  waits 10 ns and **then** increments `ticks`.

So a tick happens at simulated times 10 ns, 20 ns, 30 ns, …

## Concepts
- Simulation has its own notion of time (`sc_time`, `sc_time_stamp()`),
  separate from wall-clock time.
- `wait(10, SC_NS);` suspends an `SC_THREAD` until 10 ns of simulated time pass.
- `sc_start(d)` advances simulation by `d`. Calling it again *resumes* from
  where it stopped — time is cumulative, not reset.

## Run
```
./check.sh 02
```
The test advances time in chunks and checks `ticks` at each point.
