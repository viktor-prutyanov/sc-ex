#pragma once
#include <systemc.h>

// Implement the SyncFifo described in README.md. Depth = 4.

SC_MODULE(SyncFifo) {
    sc_in<bool>         clk, rst, wr, rd;
    sc_in<sc_uint<8> >  din;
    sc_out<sc_uint<8> > dout;
    sc_out<bool>        full, empty;
    sc_out<sc_uint<3> > count;

    static const unsigned DEPTH = 4;
    sc_uint<8> mem[DEPTH];
    unsigned   wptr = 0, rptr = 0, cnt = 0;

    SC_CTOR(SyncFifo) {
        // TODO: SC_METHOD(tick); sensitive << clk.pos();
    }

    // TODO: void tick() { ... reset; read-then-write; update flags/count ... }
};
