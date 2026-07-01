# 07 — FIFO Channels

**Goal:** use `sc_fifo`, the built-in blocking point-to-point channel.

Implement a streaming module `Doubler` in `solution.h`:

- ports:
  - `sc_fifo_in<int>  din;`
  - `sc_fifo_out<int> dout;`
- one `SC_THREAD` that loops forever: read one value from `din`, write `2*value`
  to `dout`.

## Concepts
- `sc_fifo<T> f(depth);` is a channel with blocking semantics.
- A module connects to it through `sc_fifo_in<T>` / `sc_fifo_out<T>` ports.
- `din.read()` blocks the thread while the FIFO is empty; `dout.write(v)` blocks
  while it is full. This back-pressure is automatic — you don't manage it.
- Non-blocking variants exist: `nb_read`, `nb_write`, `num_available()`.

## Run
```
./check.sh 07
```
The testbench pre-loads the input FIFO, runs, and reads the output FIFO back.
