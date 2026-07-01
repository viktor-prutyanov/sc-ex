#pragma once
#include <systemc.h>
#include <tlm.h>
#include <tlm_utils/simple_initiator_socket.h>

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
        if (rst.read()) {
            ready.write(false);
            error.write(false);
            rdata.write(0);
            return;
        }

        ready.write(false);
        error.write(false);
        if (!req.read()) {
            return;
        }

        unsigned data = wr.read() ? wdata.read().to_uint() : 0u;
        tlm::tlm_generic_payload trans;
        sc_time delay = SC_ZERO_TIME;
        trans.set_command(wr.read() ? tlm::TLM_WRITE_COMMAND : tlm::TLM_READ_COMMAND);
        trans.set_address(addr.read().to_uint());
        trans.set_data_ptr(reinterpret_cast<unsigned char*>(&data));
        trans.set_data_length(4);
        trans.set_streaming_width(4);
        trans.set_byte_enable_ptr(nullptr);
        trans.set_dmi_allowed(false);
        trans.set_response_status(tlm::TLM_INCOMPLETE_RESPONSE);

        socket->b_transport(trans, delay);

        if (!wr.read() && trans.get_response_status() == tlm::TLM_OK_RESPONSE) {
            rdata.write(sc_uint<32>(data));
        }
        ready.write(true);
        error.write(trans.get_response_status() != tlm::TLM_OK_RESPONSE);
    }
};
