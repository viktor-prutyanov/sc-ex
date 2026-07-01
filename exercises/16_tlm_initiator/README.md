# 16 — TLM-2.0 Initiator

**Goal:** generate blocking TLM transactions from an initiator module.

Implement `TrafficGenerator` in `solution.h`. The testbench provides a memory
target and binds your initiator socket to it.

Members:
- `tlm_utils::simple_initiator_socket<TrafficGenerator> socket;` named
  `"socket"`
- public result fields:
  - `unsigned read0`, `read4`
  - `int status_write`, `status_read`, `status_oob`

When simulation starts, one thread must:
1. write `0xCAFEBABE` to address `0`;
2. write `0x0BADF00D` to address `4`;
3. read both addresses back into `read0` and `read4`;
4. attempt a 4-byte read at address `254` and store its response in
   `status_oob`.

Store the first successful write response in `status_write` and the first
successful read response in `status_read`.

## Concepts
- `simple_initiator_socket`.
- Building a `tlm_generic_payload`.
- Checking `get_response_status()` after `b_transport`.

## Run
```
./check.sh 16
```
