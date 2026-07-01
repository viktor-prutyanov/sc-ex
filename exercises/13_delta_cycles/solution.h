#pragma once
#include <systemc.h>

// Implement the DeltaProbe described in README.md.

SC_MODULE(DeltaProbe) {
    sc_signal<int> sig;

    int before_delta = -1;
    int after_delta = -1;
    int after_second_write = -1;
    int after_second_delta = -1;

    SC_CTOR(DeltaProbe) {
        // TODO: register one SC_THREAD.
    }

    // TODO: write sig, sample before/after wait(SC_ZERO_TIME), repeat.
};
