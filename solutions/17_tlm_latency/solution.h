#pragma once
#include <systemc.h>
#include <tlm.h>
#include <tlm_utils/simple_target_socket.h>
#include <vector>
#include <cstring>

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
        tlm::tlm_command cmd = trans.get_command();
        sc_dt::uint64 addr = trans.get_address();
        unsigned char* ptr = trans.get_data_ptr();
        unsigned len = trans.get_data_length();

        if (addr + len > mem.size()) {
            trans.set_response_status(tlm::TLM_ADDRESS_ERROR_RESPONSE);
            return;
        }

        if (cmd == tlm::TLM_WRITE_COMMAND) {
            std::memcpy(&mem[addr], ptr, len);
            delay += write_latency;
        } else if (cmd == tlm::TLM_READ_COMMAND) {
            std::memcpy(ptr, &mem[addr], len);
            delay += read_latency;
        }
        trans.set_response_status(tlm::TLM_OK_RESPONSE);
    }
};
