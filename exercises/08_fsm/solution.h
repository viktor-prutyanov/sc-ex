#pragma once
#include <systemc.h>

// Implement the SeqDetector module described in README.md.

SC_MODULE(SeqDetector) {
    sc_in<bool>  clk, rst, din;
    sc_out<bool> det;

    enum state_t { S0, S1, S2 };
    state_t state = S0;

    SC_CTOR(SeqDetector) {
        SC_METHOD(tick);

        sensitive << clk.pos();
    }

    void tick() {
        // TODO: implement the clocked sequence detector.
        if (rst.read()) state = S0;
        det.write(false);
    }
};
