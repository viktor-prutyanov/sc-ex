# 06 — Events & Process Synchronization

**Goal:** coordinate two processes with `sc_event` and a request/acknowledge
handshake — no clock, no signals.

Implement a module `Handshake` in `solution.h` with:

- **public** members:
  - `std::vector<int> received;`  — filled by the consumer
  - `int data = 0;`               — the shared data slot
  - `sc_event req, ack;`          — the two handshake events
- two `SC_THREAD` processes:
  - **producer**: for `i = 0 .. 4`, put `i*i` into `data`, fire `req`, then wait
    for `ack` before producing the next item. After the 5th item it returns.
  - **consumer**: loop forever — wait for `req`, append `data` to `received`,
    then fire `ack`.

After the run, `received` must equal `{0, 1, 4, 9, 16}`.

## Concepts
- `sc_event e;` — a synchronization object processes can wait on / notify.
- `wait(e);` suspends an `SC_THREAD` until `e` is notified.
- Notification flavours:
  - `e.notify();`               *immediate* — wakes waiters in the current
    evaluation; subtle and easy to mis-time. **Avoid here.**
  - `e.notify(SC_ZERO_TIME);`   *delta* — wakes them in the next delta cycle.
  - `e.notify(t);`              *timed* — after `t`.
- For a clean handshake use **delta** notification (`SC_ZERO_TIME`) on both
  `req` and `ack`. Think about what would dead-/live-lock with immediate notify.

## Run
```
./check.sh 06
```
