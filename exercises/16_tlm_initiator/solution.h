#pragma once
#include <systemc.h>
#include <tlm.h>
#include <tlm_utils/simple_initiator_socket.h>

// Implement the TrafficGenerator described in README.md.

struct TrafficGenerator : sc_module {
    tlm_utils::simple_initiator_socket<TrafficGenerator> socket;

    unsigned read0 = 0;
    unsigned read4 = 0;
    int status_write = -1;
    int status_read = -1;
    int status_oob = -1;

    SC_HAS_PROCESS(TrafficGenerator);
    TrafficGenerator(sc_module_name nm) : sc_module(nm), socket("socket") {
        // TODO: register one SC_THREAD.
    }

    // TODO: create a helper that sends one generic-payload transaction.
    // TODO: in the thread, write/read the required addresses and statuses.
};
