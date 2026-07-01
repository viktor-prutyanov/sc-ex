#pragma once
#include <systemc.h>

// Implement the Pulser module described in README.md.

SC_MODULE(Pulser) {
    int ticks = 0;

    SC_CTOR(Pulser) {
        SC_THREAD(run);
    }

    void run() {
        // TODO: wait 10 ns in a loop and increment ticks each time.
    }
};
