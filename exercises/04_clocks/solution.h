#pragma once
#include <systemc.h>

// Implement the Counter module described in README.md.

SC_MODULE(Counter) {
    sc_in<bool>        clk, rst, en, up;
    sc_out<sc_uint<8>> count;

    SC_CTOR(Counter) {
        SC_METHOD(tick);
        
        sensitive << clk.pos();
    }

    void tick() { 
        // TODO: synchronous reset, enable, and up/down count.
        count.write(0);
    }
};
