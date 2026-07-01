# 03 — Ports, Signals & Combinational Logic

**Goal:** connect modules to the outside world and model combinational logic.

Implement a 1-bit **full adder** module `FullAdder` in `solution.h` with these
ports:

- inputs:  `sc_in<bool> a, b, cin;`
- outputs: `sc_out<bool> sum, cout;`

Behaviour (purely combinational):
- `sum  = a XOR b XOR cin`
- `cout = 1` iff at least two of `a, b, cin` are 1 (the carry out)

## Concepts
- `sc_in<T>` / `sc_out<T>` are ports; the testbench binds them to `sc_signal<T>`.
- Read a port with `.read()`, write an output with `.write(value)`.
- A combinational block is an `SC_METHOD` whose **sensitivity list** names every
  input it reads:  `SC_METHOD(comb); sensitive << a << b << cin;`
  The method re-runs whenever any listed input changes.
- An `SC_METHOD` runs to completion each time (no `wait`), unlike an `SC_THREAD`.

## Run
```
./check.sh 03
```
The test drives all 8 input combinations and checks `sum`/`cout`.
