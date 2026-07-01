// Test harness for exercise 16. Do not edit.
#include <systemc.h>
#include <tlm.h>
#include <tlm_utils/simple_target_socket.h>
#include <solution.h>
#include <check.h>
#include <cstring>
#include <vector>

struct TestMemory : sc_module {
    tlm_utils::simple_target_socket<TestMemory> socket;
    std::vector<unsigned char> mem;

    TestMemory(sc_module_name nm) : sc_module(nm), socket("socket"), mem(256, 0) {
        socket.register_b_transport(this, &TestMemory::b_transport);
    }

    void b_transport(tlm::tlm_generic_payload& trans, sc_time&) {
        const sc_dt::uint64 addr = trans.get_address();
        const unsigned len = trans.get_data_length();
        if (addr + len > mem.size()) {
            trans.set_response_status(tlm::TLM_ADDRESS_ERROR_RESPONSE);
            return;
        }
        if (trans.get_command() == tlm::TLM_WRITE_COMMAND) {
            std::memcpy(&mem[addr], trans.get_data_ptr(), len);
        } else if (trans.get_command() == tlm::TLM_READ_COMMAND) {
            std::memcpy(trans.get_data_ptr(), &mem[addr], len);
        }
        trans.set_response_status(tlm::TLM_OK_RESPONSE);
    }
};

int sc_main(int, char*[]) {
    TestMemory mem("mem");
    TrafficGenerator gen("gen");
    gen.socket.bind(mem.socket);

    sc_start();

    CHECK_EQ(gen.status_write, (int)tlm::TLM_OK_RESPONSE);
    CHECK_EQ(gen.status_read, (int)tlm::TLM_OK_RESPONSE);
    CHECK_EQ_MSG(gen.read0, 0xCAFEBABEu, "read back addr 0");
    CHECK_EQ_MSG(gen.read4, 0x0BADF00Du, "read back addr 4");
    CHECK_EQ_MSG(gen.status_oob, (int)tlm::TLM_ADDRESS_ERROR_RESPONSE,
                 "out-of-range read -> address error");
    return CHECK_REPORT();
}
