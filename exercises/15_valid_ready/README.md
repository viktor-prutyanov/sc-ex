# 15 — Valid/Ready Pipeline Stage

**Goal:** model a one-stage streaming pipeline with backpressure.

Implement `PipelineStage` in `solution.h`.

Ports:
- `sc_in<bool> clk;`
- `sc_in<bool> rst;` — synchronous, active-high
- `sc_in<bool> in_valid;`
- `sc_out<bool> in_ready;`
- `sc_in<sc_uint<8> > in_data;`
- `sc_out<bool> out_valid;`
- `sc_in<bool> out_ready;`
- `sc_out<sc_uint<8> > out_data;`

The stage stores at most one item. When it accepts an input item, it stores
`in_data + 1`. It may accept input when the register is empty or when the
current output is being accepted in the same cycle.

On reset, clear the valid bit and drive `out_data` to zero.

## Concepts
- `valid/ready` handshake.
- Backpressure: when the downstream side is not ready, upstream must see
  `in_ready == false` if the stage is full.
- Registered valid/data with combinational ready.

## Run
```
./check.sh 15
```
