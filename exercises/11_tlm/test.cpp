// Test harness for exercise 11. Do not edit.
#include <systemc.h>
#include <tlm.h>
#include <tlm_utils/simple_initiator_socket.h>
#include <solution.h>
#include <check.h>

struct Initiator : sc_module {
    tlm_utils::simple_initiator_socket<Initiator> socket;

    // results captured for the test
    unsigned read0 = 0, read4 = 0;
    int status_write = -1, status_read = -1, status_oob = -1;

    SC_HAS_PROCESS(Initiator);
    Initiator(sc_module_name nm) : sc_module(nm), socket("socket") {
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
        unsigned w0 = 0xDEADBEEF, w4 = 0x12345678, scratch = 0;
        status_write = txn(tlm::TLM_WRITE_COMMAND, 0, w0);
        txn(tlm::TLM_WRITE_COMMAND, 4, w4);

        scratch = 0; status_read = txn(tlm::TLM_READ_COMMAND, 0, scratch); read0 = scratch;
        scratch = 0; txn(tlm::TLM_READ_COMMAND, 4, scratch);                read4 = scratch;

        unsigned dummy = 0;                       // 254 + 4 = 258 > 256
        status_oob = txn(tlm::TLM_WRITE_COMMAND, 254, dummy);
    }
};

int sc_main(int, char*[]) {
    Memory    mem("mem");          // default 256 bytes
    Initiator ini("ini");
    ini.socket.bind(mem.socket);

    sc_start();

    CHECK_EQ(ini.status_write, (int)tlm::TLM_OK_RESPONSE);
    CHECK_EQ(ini.status_read,  (int)tlm::TLM_OK_RESPONSE);
    CHECK_EQ_MSG(ini.read0, 0xDEADBEEFu, "read back addr 0");
    CHECK_EQ_MSG(ini.read4, 0x12345678u, "read back addr 4");
    CHECK_EQ_MSG(ini.status_oob, (int)tlm::TLM_ADDRESS_ERROR_RESPONSE,
                 "out-of-range -> address error");
    return CHECK_REPORT();
}
