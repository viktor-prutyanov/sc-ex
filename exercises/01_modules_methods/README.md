# 01 — Modules & Processes

**Goal:** the absolute basics of a SystemC design unit.

Implement a module `Squarer` in `solution.h` with:

- two **public** data members:
  - `int  in;`   — the testbench sets this *before* the simulation starts
  - `long out;`  — you must compute this
- exactly one **process** (an `SC_THREAD`) that, when the simulation starts,
  reads `in` and stores `in * in` into `out`.

Note the types: `in` is 32-bit but the product can be large, so accumulate the
multiplication in `long` to avoid overflow (think about why `(long)in * in`
differs from `(long)(in * in)`).

## Concepts
- `SC_MODULE(Name) { ... };` declares a module (it's a `struct` deriving from `sc_module`).
- `SC_CTOR(Name) { ... }` is the constructor; register processes inside it.
- `SC_THREAD(method)` registers a member function as a thread process. A thread
  runs once when simulation starts and stops at its first `return` (or `wait`).
- A *method* alternative is `SC_METHOD` — try rewriting it that way once it works.

## Run
```
./check.sh 01
```
