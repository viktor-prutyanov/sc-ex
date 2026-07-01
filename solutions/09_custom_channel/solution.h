#pragma once
#include <systemc.h>

template <class T>
class chan_if : virtual public sc_interface {
public:
    virtual void put(const T& v) = 0;
    virtual T    get()           = 0;
};

template <class T>
class one_slot : public chan_if<T>, public sc_prim_channel {
public:
    explicit one_slot(sc_module_name nm = sc_gen_unique_name("one_slot"))
        : sc_prim_channel(nm) {}

    void put(const T& v) override {
        while (full_) wait(read_ev_);
        val_  = v;
        full_ = true;
        write_ev_.notify(SC_ZERO_TIME);
    }

    T get() override {
        while (!full_) wait(write_ev_);
        T v   = val_;
        full_ = false;
        read_ev_.notify(SC_ZERO_TIME);
        return v;
    }

private:
    T        val_{};
    bool     full_ = false;
    sc_event write_ev_, read_ev_;
};
