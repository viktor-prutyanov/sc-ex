# 11 — TLM-2.0 Memory Target

**Goal:** model at the transaction level with TLM-2.0 sockets and the generic
payload — the modern way to describe SoC communication.

Implement a `Memory` target module in `solution.h`. The testbench is an
*initiator* that sends transactions to your target's socket.

`Memory` must have:
- `tlm_utils::simple_target_socket<Memory> socket;` (named `"socket"`)
- a byte-addressable backing store of `size` bytes (default 256), zero-initialized
- a registered `b_transport(tlm::tlm_generic_payload& trans, sc_time& delay)` that:
  - reads `command`, `address`, `data_ptr`, `data_length` from `trans`;
  - if `address + length` exceeds the memory size →
    `set_response_status(tlm::TLM_ADDRESS_ERROR_RESPONSE)` and return;
  - on `TLM_WRITE_COMMAND`: copy `length` bytes from the payload into memory;
  - on `TLM_READ_COMMAND`: copy `length` bytes from memory into the payload;
  - on success: `set_response_status(tlm::TLM_OK_RESPONSE)`.

## Concepts
- A *generic payload* (`tlm_generic_payload`) carries command / address /
  data pointer / length / response status for one transaction.
- `simple_target_socket` + `register_b_transport(this, &Memory::b_transport)`
  wires incoming blocking transport calls to your method.
- `b_transport` is the *blocking transport* call: the initiator calls
  `socket->b_transport(trans, delay)` and your target services it in place.
- Always set a response status; the default is `TLM_INCOMPLETE_RESPONSE`.
- `memcpy` between `trans.get_data_ptr()` and your store is the norm (include
  `<cstring>`).

## Run
```
./check.sh 11
```
