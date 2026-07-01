#pragma once
#include <systemc.h>

SC_MODULE(Squarer) {
    int  in  = 0;
    long out = 0;

    SC_CTOR(Squarer) {
        SC_THREAD(compute);
    }

    void compute() {
        out = static_cast<long>(in) * in;
    }
};
