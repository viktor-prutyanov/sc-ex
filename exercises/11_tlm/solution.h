#pragma once
#include <systemc.h>
#include <tlm.h>
#include <tlm_utils/simple_target_socket.h>
#include <vector>
#include <cstring>

// Implement the Memory target described in README.md.

struct Memory : sc_module {
    tlm_utils::simple_target_socket<Memory> socket;
    std::vector<unsigned char> mem;

    Memory(sc_module_name nm, size_t size = 256)
        : sc_module(nm), socket("socket"), mem(size, 0) {
        socket.register_b_transport(this, &Memory::b_transport);
    }

    void b_transport(tlm::tlm_generic_payload& trans, sc_core::sc_time& delay) {
        // TODO: read command/address/data_ptr/length, do bounds check,
        //       service read/write, and set the response status.
        trans.set_response_status(tlm::TLM_GENERIC_ERROR_RESPONSE);
        (void)delay;
    }
};
