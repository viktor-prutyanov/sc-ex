#pragma once
#include <systemc.h>
#include <tlm.h>
#include <tlm_utils/simple_initiator_socket.h>

struct TrafficGenerator : sc_module {
    tlm_utils::simple_initiator_socket<TrafficGenerator> socket;

    unsigned read0 = 0;
    unsigned read4 = 0;
    int status_write = -1;
    int status_read = -1;
    int status_oob = -1;

    SC_HAS_PROCESS(TrafficGenerator);
    TrafficGenerator(sc_module_name nm) : sc_module(nm), socket("socket") {
        SC_THREAD(run);
    }

    int txn(tlm::tlm_command cmd, sc_dt::uint64 addr, unsigned& data) {
        tlm::tlm_generic_payload trans;
        sc_time delay = SC_ZERO_TIME;
        trans.set_command(cmd);
        trans.set_address(addr);
        trans.set_data_ptr(reinterpret_cast<unsigned char*>(&data));
        trans.set_data_length(4);
        trans.set_streaming_width(4);
        trans.set_byte_enable_ptr(nullptr);
        trans.set_dmi_allowed(false);
        trans.set_response_status(tlm::TLM_INCOMPLETE_RESPONSE);
        socket->b_transport(trans, delay);
        return trans.get_response_status();
    }

    void run() {
        unsigned w0 = 0xCAFEBABE;
        unsigned w4 = 0x0BADF00D;
        status_write = txn(tlm::TLM_WRITE_COMMAND, 0, w0);
        txn(tlm::TLM_WRITE_COMMAND, 4, w4);

        read0 = 0;
        status_read = txn(tlm::TLM_READ_COMMAND, 0, read0);
        read4 = 0;
        txn(tlm::TLM_READ_COMMAND, 4, read4);

        unsigned dummy = 0;
        status_oob = txn(tlm::TLM_READ_COMMAND, 254, dummy);
    }
};
