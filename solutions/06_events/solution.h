#pragma once
#include <systemc.h>
#include <vector>

SC_MODULE(Handshake) {
    std::vector<int> received;
    int      data = 0;
    sc_event req, ack;

    SC_CTOR(Handshake) {
        SC_THREAD(producer);
        SC_THREAD(consumer);
    }

    void producer() {
        for (int i = 0; i < 5; ++i) {
            data = i * i;
            req.notify(SC_ZERO_TIME);
            wait(ack);
        }
    }

    void consumer() {
        while (true) {
            wait(req);
            received.push_back(data);
            ack.notify(SC_ZERO_TIME);
        }
    }
};
