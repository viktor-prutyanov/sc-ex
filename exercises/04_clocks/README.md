# 04 — Clocks & Synchronous Logic

**Goal:** model a clocked (sequential) circuit with a registered output.

Implement an 8-bit up/down counter `Counter` in `solution.h` with ports:

- `sc_in<bool> clk;`              — clock
- `sc_in<bool> rst;`              — **synchronous**, active-high reset
- `sc_in<bool> en;`              — enable
- `sc_in<bool> up;`              — direction: 1 = count up, 0 = count down
- `sc_out<sc_uint<8>> count;`     — current value

On each **rising edge** of `clk`:
1. if `rst` is 1 → `count` becomes 0;
2. else if `en` is 1 → `count` += 1 when `up`, or -= 1 when not `up`
   (wrap-around mod 256 is fine — that's how `sc_uint<8>` behaves);
3. else `count` is unchanged.

Everything is decided by the values sampled **at the clock edge** (synchronous).

## Concepts
- `sc_clock clk("clk", 10, SC_NS);` is a signal that toggles on its own.
- `SC_METHOD(tick); sensitive << clk.pos();` runs the method only on rising edges.
  (`clk.neg()` = falling edge.)
- A registered output: you assign `count.write(next)` and the new value becomes
  visible *after* the edge — exactly like a hardware flip-flop.
- You may read an output port back with `count.read()` to get its current value.

## Run
```
./check.sh 04
```
