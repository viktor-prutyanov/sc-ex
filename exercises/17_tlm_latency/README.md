# 17 — TLM Latency Annotation

**Goal:** model target latency through the `delay` argument of `b_transport`.

Implement `LatencyMemory` in `solution.h`.

It is a byte-addressable TLM memory target like exercise 11, with:
- `tlm_utils::simple_target_socket<LatencyMemory> socket;` named `"socket"`
- zero-initialized backing store, default size 256 bytes
- constructor defaults:
  - write latency: `5 ns`
  - read latency: `11 ns`

For in-range transactions:
- writes copy bytes from the payload into memory and add write latency to
  `delay`;
- reads copy bytes from memory into the payload and add read latency to
  `delay`;
- response is `TLM_OK_RESPONSE`.

For out-of-range transactions, set `TLM_ADDRESS_ERROR_RESPONSE` and leave
`delay` unchanged.

## Concepts
- `b_transport` is functionally immediate, but timing is annotated by mutating
  the `sc_time& delay` parameter.
- Initiators may accumulate delay across many transactions.

## Run
```
./check.sh 17
```
