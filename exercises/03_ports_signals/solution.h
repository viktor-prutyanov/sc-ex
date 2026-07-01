#pragma once
#include <systemc.h>

// Implement the FullAdder module described in README.md.

SC_MODULE(FullAdder) {
    sc_in<bool>  a, b, cin;
    sc_out<bool> sum, cout;

    SC_CTOR(FullAdder) {
        SC_METHOD(comb);

        sensitive << a;
        sensitive << b;
        sensitive << cin;
    }

    void comb() {
        // TODO: drive sum and cout for a one-bit full adder.
        sum.write(false);
        cout.write(false);
    }
};
