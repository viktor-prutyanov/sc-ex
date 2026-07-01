#pragma once
#include <systemc.h>

// Implement the Doubler module described in README.md.

SC_MODULE(Doubler) {
    sc_fifo_in<int>  din;
    sc_fifo_out<int> dout;

    SC_CTOR(Doubler) {
        SC_THREAD(run);
    }

    void run() {
        // TODO: repeatedly read from din and write doubled values to dout.
    }
};
