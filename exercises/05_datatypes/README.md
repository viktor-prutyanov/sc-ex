# 05 — SystemC Data Types

**Goal:** the hardware-oriented numeric types and bit manipulation.

Implement a combinational module `BitOps` in `solution.h`:

- inputs:  `sc_in<sc_uint<16> > x, y;`
- outputs:
  - `sc_out<sc_uint<16> > sum;`     — `x + y`, truncated to 16 bits (wraps)
  - `sc_out<bool>          bit3;`    — bit 3 of `x` (0-indexed, LSB = bit 0)
  - `sc_out<sc_uint<8> >   lowbyte;` — the low 8 bits of `x`
  - `sc_out<sc_uint<32> >  concat;`  — `x` in the high half, `y` in the low half
  - `sc_out<sc_uint<16> >  rev;`     — `x` with its 16 bits reversed
                                       (bit 0 <-> bit 15, bit 1 <-> bit 14, …)

All outputs update whenever `x` or `y` changes (combinational).

## Concepts
- `sc_uint<W>` / `sc_int<W>` are fixed-width integers; arithmetic wraps at `W` bits.
- Single bit:  `x[3]`  (returns a bit you can compare to true/false).
- Bit range:  `x.range(7, 0)`  (high index first) — also `x(7, 0)`.
- Concatenation:  `(x, y)` builds a wider value, `x` occupying the high bits.
  Assign it like `concat.write((x.read(), y.read()));`
- For the reversal, a small loop copying `out[i] = in[15 - i]` is fine.

## Run
```
./check.sh 05
```
