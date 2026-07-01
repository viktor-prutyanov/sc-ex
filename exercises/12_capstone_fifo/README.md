# 12 — Capstone: Synchronous FIFO (RTL)

**Goal:** put it all together — a clocked, register-based FIFO of depth 4,
built from scratch (no `sc_fifo`). This is real RTL: memory array, read/write
pointers, occupancy counter, and status flags.

Implement `SyncFifo` in `solution.h`. Ports:
- `sc_in<bool>        clk;`
- `sc_in<bool>        rst;`   — synchronous, active-high
- `sc_in<bool>        wr;`    — write request
- `sc_in<bool>        rd;`    — read request
- `sc_in<sc_uint<8> > din;`
- `sc_out<sc_uint<8> > dout;` — data presented when a read occurs (registered)
- `sc_out<bool>        full;`
- `sc_out<bool>        empty;`
- `sc_out<sc_uint<3> > count;` — number of items stored (0..4)

Depth is **4**. Behaviour on each rising edge:
1. `rst` → clear: pointers and `count` to 0, `dout` to 0.
2. otherwise, evaluate **read first, then write** for the cycle:
   - if `rd` and not empty: present `mem[rptr]` on `dout`, advance read pointer,
     decrement occupancy;
   - if `wr` and not full *(after the read above)*: store `din` at `wptr`,
     advance write pointer, increment occupancy.
3. A write while `full` (and no concurrent read) is ignored; a read while
   `empty` is ignored.

`full`, `empty`, `count` reflect the occupancy **after** the edge (registered).

## Concepts you are combining
- Clocked process (`clk.pos()`), synchronous reset (ex. 04/08).
- `sc_uint<>` arithmetic and a small memory array (ex. 05).
- Pointer/counter state in members, FSM-like control (ex. 08).
- Registered outputs reflecting next state.

## Run
```
./check.sh 12
```

This is the hardest one — the test drives fills, drains, overflow/underflow
attempts, and simultaneous read+write, comparing against a software model.
