# 14 — Tracing and VCD Debug

**Goal:** expose useful signals to a waveform file.

Implement `TraceCounter` in `solution.h`.

Ports:
- `sc_in<bool> clk;`
- `sc_in<bool> rst;` — synchronous, active-high
- `sc_in<bool> en;`
- `sc_out<sc_uint<4> > count;`

Behaviour on each rising clock edge:
1. `rst` clears `count` to zero;
2. otherwise, `en` increments `count`;
3. when `en` is low, `count` holds.

Also implement:
```cpp
void trace(sc_trace_file* tf);
```

It must call `sc_trace` for `clk`, `rst`, `en`, and `count` using those exact
trace names.

## Concepts
- `sc_create_vcd_trace_file` / `sc_close_vcd_trace_file`.
- `sc_trace(tf, signal, "name")`.
- Waveforms are often the fastest way to debug clocked SystemC models.

## Run
```
./check.sh 14
```
