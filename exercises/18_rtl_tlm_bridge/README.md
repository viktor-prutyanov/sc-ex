# 18 — RTL Port to TLM Bridge

**Goal:** connect an RTL-style bus interface to a TLM memory target.

Implement `BusToTlmBridge` in `solution.h`.

RTL-side ports:
- `sc_in<bool> clk;`
- `sc_in<bool> rst;` — synchronous, active-high
- `sc_in<bool> req;` — one-cycle transaction request
- `sc_in<bool> wr;` — `1` for write, `0` for read
- `sc_in<sc_uint<8> > addr;`
- `sc_in<sc_uint<32> > wdata;`
- `sc_out<sc_uint<32> > rdata;`
- `sc_out<bool> ready;` — one-cycle response pulse
- `sc_out<bool> error;`

TLM side:
- `tlm_utils::simple_initiator_socket<BusToTlmBridge> socket;` named
  `"socket"`

On each rising edge:
1. reset clears `ready`, `error`, and `rdata`;
2. when `req` is high, issue one 4-byte TLM transaction to `addr`;
3. for reads, copy the returned data to `rdata`;
4. pulse `ready` high for that cycle;
5. set `error` when the TLM response is not `TLM_OK_RESPONSE`.

This is written as a pure SystemC bridge, but the RTL-side ports are shaped so a
Verilated block can drive them later.

## Concepts
- Translating cycle-level control signals into TLM generic payloads.
- Keeping a stable RTL-facing contract while the backend is transaction-level.
- Checking TLM response status and reporting it back to RTL.

## Run
```
./check.sh 18
```
