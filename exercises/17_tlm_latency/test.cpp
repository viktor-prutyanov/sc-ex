// Test harness for exercise 17. Do not edit.
#include <systemc.h>
#include <tlm.h>
#include <tlm_utils/simple_initiator_socket.h>
#include <solution.h>
#include <check.h>

struct LatencyInitiator : sc_module {
    tlm_utils::simple_initiator_socket<LatencyInitiator> socket;
    sc_time write_delay = SC_ZERO_TIME;
    sc_time read_delay = SC_ZERO_TIME;
    sc_time oob_delay = SC_ZERO_TIME;
    unsigned read0 = 0;
    int status_write = -1;
    int status_read = -1;
    int status_oob = -1;

    SC_HAS_PROCESS(LatencyInitiator);
    LatencyInitiator(sc_module_name nm) : sc_module(nm), socket("socket") {
        SC_THREAD(run);
    }

    int txn(tlm::tlm_command cmd, sc_dt::uint64 addr, unsigned& data, sc_time& delay) {
        tlm::tlm_generic_payload trans;
        trans.set_command(cmd);
        trans.set_address(addr);
        trans.set_data_ptr(reinterpret_cast<unsigned char*>(&data));
        trans.set_data_length(4);
        trans.set_streaming_width(4);
        trans.set_byte_enable_ptr(nullptr);
        trans.set_response_status(tlm::TLM_INCOMPLETE_RESPONSE);
        socket->b_transport(trans, delay);
        return trans.get_response_status();
    }

    void run() {
        unsigned data = 0xA5A55A5A;
        status_write = txn(tlm::TLM_WRITE_COMMAND, 0, data, write_delay);
        read0 = 0;
        status_read = txn(tlm::TLM_READ_COMMAND, 0, read0, read_delay);
        unsigned dummy = 0;
        oob_delay = sc_time(3, SC_NS);
        status_oob = txn(tlm::TLM_READ_COMMAND, 254, dummy, oob_delay);
    }
};

int sc_main(int, char*[]) {
    LatencyMemory mem("mem");
    LatencyInitiator ini("ini");
    ini.socket.bind(mem.socket);

    sc_start();

    CHECK_EQ(ini.status_write, (int)tlm::TLM_OK_RESPONSE);
    CHECK_EQ(ini.status_read, (int)tlm::TLM_OK_RESPONSE);
    CHECK_EQ_MSG(ini.read0, 0xA5A55A5Au, "read data");
    CHECK_EQ_MSG(ini.write_delay, sc_time(5, SC_NS), "write delay");
    CHECK_EQ_MSG(ini.read_delay, sc_time(11, SC_NS), "read delay");
    CHECK_EQ_MSG(ini.status_oob, (int)tlm::TLM_ADDRESS_ERROR_RESPONSE, "oob status");
    CHECK_EQ_MSG(ini.oob_delay, sc_time(3, SC_NS), "oob leaves delay unchanged");
    return CHECK_REPORT();
}
