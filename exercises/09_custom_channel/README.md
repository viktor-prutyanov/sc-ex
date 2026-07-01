# 09 — Custom Primitive Channel & Interface

**Goal:** build your own channel — the mechanism behind `sc_fifo` & friends.

The interface is given to you (do **not** change it):

```cpp
template <class T>
class chan_if : virtual public sc_interface {
public:
    virtual void put(const T& v) = 0;   // store v; block while full
    virtual T    get()           = 0;   // return a value; block while empty
};
```

Implement a **one-slot blocking channel** `one_slot<T>` (capacity 1) in
`solution.h`:

- it derives from `chan_if<T>` **and** `sc_prim_channel`;
- `put` blocks the calling process while the slot is full, stores the value,
  and wakes any waiting `get`;
- `get` blocks while the slot is empty, removes and returns the value, and wakes
  any waiting `put`.

Capacity 1 forces the producer and consumer into lock-step; the test relies on
that to prove the blocking works.

## Concepts
- An `sc_interface` is a set of pure-virtual methods a channel provides.
- A channel implementing it can derive from `sc_prim_channel` (the base for
  primitive channels). Give its constructor a name, defaulting to
  `sc_gen_unique_name("one_slot")`.
- Inside `put`/`get` you may call `wait(some_event)` and `event.notify(...)` —
  they run in the context of whichever process called the method.
- Modules reach the channel through `sc_port<chan_if<T> >` and call
  `port->put(v)` / `port->get()`.

## Run
```
./check.sh 09
```
