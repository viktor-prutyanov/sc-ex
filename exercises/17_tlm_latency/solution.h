#pragma once
#include <systemc.h>
#include <tlm.h>
#include <tlm_utils/simple_target_socket.h>
#include <vector>
#include <cstring>

// Implement the LatencyMemory described in README.md.

struct LatencyMemory : sc_module {
    tlm_utils::simple_target_socket<LatencyMemory> socket;
    std::vector<unsigned char> mem;
    sc_time write_latency;
    sc_time read_latency;

    LatencyMemory(sc_module_name nm, size_t size = 256,
                  sc_time wr = sc_time(5, SC_NS),
                  sc_time rd = sc_time(11, SC_NS))
        : sc_module(nm), socket("socket"), mem(size, 0),
          write_latency(wr), read_latency(rd) {
        socket.register_b_transport(this, &LatencyMemory::b_transport);
    }

    void b_transport(tlm::tlm_generic_payload& trans, sc_time& delay) {
        // TODO: bounds check, service read/write, add the right latency,
        //       and set the response status.
        trans.set_response_status(tlm::TLM_GENERIC_ERROR_RESPONSE);
        (void)delay;
    }
};
