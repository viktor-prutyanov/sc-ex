#pragma once
#include <systemc.h>

SC_MODULE(Doubler) {
    sc_fifo_in<int>  din;
    sc_fifo_out<int> dout;

    SC_CTOR(Doubler) {
        SC_THREAD(run);
    }

    void run() {
        while (true) {
            int v = din.read();
            dout.write(2 * v);
        }
    }
};
