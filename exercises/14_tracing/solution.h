#pragma once
#include <systemc.h>

// Implement the TraceCounter described in README.md.

SC_MODULE(TraceCounter) {
    sc_in<bool> clk, rst, en;
    sc_out<sc_uint<4> > count;

    sc_uint<4> value = 0;

    SC_CTOR(TraceCounter) {
        SC_METHOD(tick);
        sensitive << clk.pos();
    }

    void tick() {
        // TODO: synchronous reset, enable increment, write count.
    }

    void trace(sc_trace_file* tf) {
        // TODO: trace clk, rst, en, and count with exact names.
        (void)tf;
    }
};
