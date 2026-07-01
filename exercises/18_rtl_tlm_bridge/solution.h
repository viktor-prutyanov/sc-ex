#pragma once
#include <systemc.h>
#include <tlm.h>
#include <tlm_utils/simple_initiator_socket.h>

// Implement the BusToTlmBridge described in README.md.

struct BusToTlmBridge : sc_module {
    sc_in<bool> clk, rst, req, wr;
    sc_in<sc_uint<8> > addr;
    sc_in<sc_uint<32> > wdata;
    sc_out<sc_uint<32> > rdata;
    sc_out<bool> ready, error;

    tlm_utils::simple_initiator_socket<BusToTlmBridge> socket;

    SC_HAS_PROCESS(BusToTlmBridge);
    BusToTlmBridge(sc_module_name nm) : sc_module(nm), socket("socket") {
        SC_METHOD(tick);
        sensitive << clk.pos();
    }

    void tick() {
        // TODO: on reset clear outputs; on req issue one 4-byte TLM transaction.
    }
};
