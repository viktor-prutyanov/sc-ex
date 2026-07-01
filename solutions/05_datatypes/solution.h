#pragma once
#include <systemc.h>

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
        sc_uint<16> X = x.read();
        sc_uint<16> Y = y.read();

        sum.write(X + Y);                 // wraps at 16 bits
        bit3.write(X[3]);
        lowbyte.write(X.range(7, 0));
        concat.write((X, Y));             // X high, Y low -> 32 bits

        sc_uint<16> r = 0;
        for (int i = 0; i < 16; ++i) r[i] = X[15 - i];
        rev.write(r);
    }
};
