# 08 — Finite State Machine

**Goal:** code a clocked FSM in the standard synthesizable style.

Implement a **"101" sequence detector** `SeqDetector` in `solution.h`. It scans a
serial bit stream and pulses its output for one cycle every time the pattern
`1 0 1` has just been observed. Detection is **overlapping**: the trailing `1`
of one match may start the next (so `1 0 1 0 1` contains **two** matches).

Ports:
- `sc_in<bool>  clk;`
- `sc_in<bool>  rst;`   — synchronous, active-high (clears state, output 0)
- `sc_in<bool>  din;`   — one input bit per clock
- `sc_out<bool> det;`   — 1 for the cycle in which a match completes

`det` is **registered** (updated on the clock edge), so the test samples it one
cycle after the bit that completes the pattern.

## Concepts
- Encode states with an `enum` and hold the current one in a member variable.
- A single clocked `SC_METHOD` (sensitive to `clk.pos()`) reads `din`, computes
  the next state, and writes `det` — the textbook "one synchronous process" style.
- Suggested states: `S0` (nothing yet), `S1` (saw `1`), `S2` (saw `10`).
  From `S2`, input `1` completes `101` → assert `det`, and go back to `S1`
  (because that `1` could begin a new match).

## Run
```
./check.sh 08
```
