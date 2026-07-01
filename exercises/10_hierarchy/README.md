# 10 — Hierarchy & Module Composition

**Goal:** build a larger module by instantiating and wiring smaller ones.

Build a 16-bit `ALU` from four leaf modules. All values are `sc_int<16>`.

**Leaf modules** (each: `sc_in<sc_int<16> > a, b;  sc_out<sc_int<16> > y;`):
- `Adder`       — `y = a + b`
- `Subtractor`  — `y = a - b`
- `AndOp`       — `y = a & b`  (bitwise)
- `OrOp`        — `y = a | b`  (bitwise)

**Top module `ALU`:**
- ports: `sc_in<sc_int<16> > a, b;  sc_in<sc_uint<2> > op;  sc_out<sc_int<16> > y;`
- instantiates one of each leaf, feeds them `a`/`b`, collects their outputs on
  internal signals, and drives `y` from the selected one:
  - `op == 0` → adder, `1` → subtractor, `2` → AndOp, `3` → OrOp.

## Concepts
- A module owns submodules as **members**; construct them in the initializer
  list with their names: `ALU(...) : u_add("u_add"), ... { }`.
- Connect submodules with internal `sc_signal`s declared as members.
- Bind ports by calling them: `u_add.a(a); u_add.b(b); u_add.y(s_add);`
  (top-level ports can be passed straight into children).
- The output mux is just an `SC_METHOD` sensitive to `op` and the four internal
  result signals.

## Run
```
./check.sh 10
```
