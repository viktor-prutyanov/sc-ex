#pragma once
#include <systemc.h>

SC_MODULE(TraceCounter) {
    sc_in<bool> clk, rst, en;
    sc_out<sc_uint<4> > count;

    sc_uint<4> value = 0;

    SC_CTOR(TraceCounter) {
        SC_METHOD(tick);
        sensitive << clk.pos();
    }

    void tick() {
        if (rst.read()) {
            value = 0;
        } else if (en.read()) {
            value = value + 1;
        }
        count.write(value);
    }

    void trace(sc_trace_file* tf) {
        sc_trace(tf, clk, "clk");
        sc_trace(tf, rst, "rst");
        sc_trace(tf, en, "en");
        sc_trace(tf, count, "count");
    }
};
