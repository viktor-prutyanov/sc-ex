#pragma once
#include <systemc.h>

SC_MODULE(Counter) {
    sc_in<bool>        clk, rst, en, up;
    sc_out<sc_uint<8>> count;

    SC_CTOR(Counter) {
        SC_METHOD(tick);
        sensitive << clk.pos();
    }

    void tick() {
        if (rst.read()) {
            count.write(0);
        } else if (en.read()) {
            sc_uint<8> c = count.read();
            count.write(up.read() ? c + 1 : c - 1);
        }
    }
};
