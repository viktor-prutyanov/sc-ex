#pragma once
#include <systemc.h>
#include <vector>

// Implement the Handshake module described in README.md.

SC_MODULE(Handshake) {
    std::vector<int> received;
    int      data = 0;
    sc_event req, ack;

    SC_CTOR(Handshake) {
        SC_THREAD(producer);
        SC_THREAD(consumer);
    }

    void producer() {
        // TODO: produce five squared values and synchronize with ack.
    }

    void consumer() {
        // TODO: wait for req, capture data, then notify ack.
    }
};
