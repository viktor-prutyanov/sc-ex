# Learn SystemC — Exercises with Self-Checking Tests

A progressive set of SystemC exercises, each with a fixed test harness so you
can write a solution and immediately verify it. Reference solutions live in a
separate `solutions/` directory — try not to peek.

## Requirements (already verified on this machine)
- SystemC 2.3.4 (system-wide; `pkg-config --cflags --libs systemc` works)
- g++ with C++17, TLM-2.0 headers

## How to work

Each exercise is a directory under `exercises/NN_topic/`:
- `README.md` — what to build and the concepts involved
- `solution.h` — **the file you edit** (a skeleton with `// TODO`s)
- `test.cpp`   — the test harness (don't edit it)

Edit `exercises/NN_topic/solution.h`, then run:

```bash
make check EX=03                 # build & test your exercise 03
make check EX=03_ports_signals   # same, by full name
make check-all                   # test all your solutions
```

You'll see per-check `[ ok ]` / `[FAIL]` lines and a final `RESULT: PASS|FAIL`.
A skeleton fails until you implement it — that's expected.

### Checking the reference (last resort)
```bash
make check-ref EX=03             # run the reference solution through the same test
make check-all-ref               # sanity-check every reference (all PASS)
```

`./check.sh ...` is kept as a compatibility wrapper around the same Makefile
targets.

## Curriculum (increasing difficulty)

| #  | Topic                          | Key concepts |
|----|--------------------------------|--------------|
| 01 | Modules & processes            | `SC_MODULE`, `SC_CTOR`, `SC_THREAD` |
| 02 | Simulation time & `wait`       | `sc_time`, `wait(t)`, incremental `sc_start` |
| 03 | Ports, signals, combinational  | `sc_in/out`, `sc_signal`, `SC_METHOD`, sensitivity |
| 04 | Clocks & synchronous logic     | `sc_clock`, `clk.pos()`, registered outputs, sync reset |
| 05 | Data types                     | `sc_uint`/`sc_int`, bit-select, `range()`, concat, reverse |
| 06 | Events & synchronization       | `sc_event`, `notify`, delta vs immediate, handshake |
| 07 | FIFO channels                  | `sc_fifo`, `sc_fifo_in/out`, blocking read/write |
| 08 | Finite state machine           | clocked FSM, enum states, sequence detector |
| 09 | Custom primitive channel       | `sc_interface`, `sc_prim_channel`, `sc_port` |
| 10 | Hierarchy & composition        | submodules, internal wiring, an ALU |
| 11 | TLM-2.0                        | sockets, generic payload, `b_transport`, a memory target |
| 12 | Capstone: synchronous FIFO     | RTL FIFO from scratch — combines everything |
| 13 | Delta cycles                   | scheduled signal updates, `wait(SC_ZERO_TIME)` |
| 14 | Tracing and VCD debug          | `sc_trace_file`, `sc_trace`, waveform inspection |
| 15 | Valid/ready pipeline           | streaming handshake, backpressure, registered data |
| 16 | TLM initiator                  | generic payload creation, response checking |
| 17 | TLM latency annotation         | mutating `sc_time& delay`, read/write timing |
| 18 | RTL port to TLM bridge         | cycle-level request ports, TLM initiator backend |

## Tips
- Read the per-exercise `README.md` first; it lists the exact interface the
  test expects (names, port directions, widths) — match them precisely.
- The clocked tests (04, 08, 12) drive the clock manually (low then high) for
  determinism; your module just needs to react to `clk.pos()`.
- A process that never `wait`s and loops forever will hang; the runner kills it
  after 20 s and reports a timeout.
- Build artifacts go to `build/` (git-ignored). Override the compiler with
  `make check EX=03 CXX=clang++` if you like.

Happy hacking.
