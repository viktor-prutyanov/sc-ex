#pragma once
#include <systemc.h>

SC_MODULE(DeltaProbe) {
    sc_signal<int> sig;

    int before_delta = -1;
    int after_delta = -1;
    int after_second_write = -1;
    int after_second_delta = -1;

    SC_CTOR(DeltaProbe) {
        SC_THREAD(run);
    }

    void run() {
        sig.write(7);
        before_delta = sig.read();
        wait(SC_ZERO_TIME);
        after_delta = sig.read();

        sig.write(9);
        after_second_write = sig.read();
        wait(SC_ZERO_TIME);
        after_second_delta = sig.read();
    }
};
