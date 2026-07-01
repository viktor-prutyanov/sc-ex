#pragma once
#include <systemc.h>

// Implement the BitOps module described in README.md.

SC_MODULE(BitOps) {
    sc_in<sc_uint<16> > x, y;
    sc_out<sc_uint<16> > sum;
    sc_out<bool>         bit3;
    sc_out<sc_uint<8> >  lowbyte;
    sc_out<sc_uint<32> > concat;
    sc_out<sc_uint<16> > rev;

    SC_CTOR(BitOps) {
        SC_METHOD(comb);
        
        sensitive << x << y;
    }

    void comb() {
        // TODO: compute the bit operations described in README.md.
        sum.write(0);
        bit3.write(false);
        lowbyte.write(0);
        concat.write(0);
        rev.write(0);
    }
};
