#pragma once
#include <systemc.h>

// ---- Given interface: do NOT change ----
template <class T>
class chan_if : virtual public sc_interface {
public:
    virtual void put(const T& v) = 0;
    virtual T    get()           = 0;
};

// ---- Implement this one-slot blocking channel ----
template <class T>
class one_slot : public chan_if<T>, public sc_prim_channel {
public:
    explicit one_slot(sc_module_name nm = sc_gen_unique_name("one_slot"))
        : sc_prim_channel(nm) {}

    void put(const T& v) override {
        // TODO: block while full, store v, and notify readers.
        (void)v;
    }

    T get() override {
        // TODO: block while empty, return the stored value, and notify writers.
        wait(write_ev_);
        return T{};
    }

private:
    T        val_{};
    bool     full_ = false;
    sc_event write_ev_, read_ev_;
};
