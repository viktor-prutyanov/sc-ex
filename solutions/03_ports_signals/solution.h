#pragma once
#include <systemc.h>

SC_MODULE(FullAdder) {
    sc_in<bool>  a, b, cin;
    sc_out<bool> sum, cout;

    SC_CTOR(FullAdder) {
        SC_METHOD(comb);
        sensitive << a << b << cin;
    }

    void comb() {
        bool A = a.read(), B = b.read(), C = cin.read();
        sum.write(A ^ B ^ C);
        cout.write((A && B) || (A && C) || (B && C));
    }
};
