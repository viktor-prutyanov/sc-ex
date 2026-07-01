#pragma once
#include <systemc.h>

SC_MODULE(Pulser) {
    int ticks = 0;

    SC_CTOR(Pulser) {
        SC_THREAD(run);
    }

    void run() {
        while (true) {
            wait(10, SC_NS);
            ++ticks;
        }
    }
};
