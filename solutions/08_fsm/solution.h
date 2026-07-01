#pragma once
#include <systemc.h>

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
        if (rst.read()) {
            state = S0;
            det.write(false);
            return;
        }
        bool d = din.read();
        bool match = false;
        switch (state) {
            case S0: state = d ? S1 : S0; break;
            case S1: state = d ? S1 : S2; break;
            case S2:
                if (d) { match = true; state = S1; }
                else   { state = S0; }
                break;
        }
        det.write(match);
    }
};
