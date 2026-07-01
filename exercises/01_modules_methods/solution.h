#pragma once
#include <systemc.h>

// Implement the Squarer module described in README.md.
//
// The skeleton below compiles but does nothing yet, so the test will FAIL
// until you register a process that computes `out`.

SC_MODULE(Squarer) {
    int  in  = 0;   // input  (set by the testbench before sc_start)
    long out = 0;   // output (you compute this)

    SC_CTOR(Squarer) {
        SC_THREAD(compute);
    }

    void compute() {
        // TODO: compute the square in long precision.
    }
};
