// Test harness for exercise 18. Do not edit.
#include <systemc.h>
#include <tlm.h>
#include <tlm_utils/simple_target_socket.h>
#include <solution.h>
#include <check.h>
#include <cstring>
#include <vector>

struct BridgeMemory : sc_module {
    tlm_utils::simple_target_socket<BridgeMemory> socket;
    std::vector<unsigned char> mem;

    BridgeMemory(sc_module_name nm) : sc_module(nm), socket("socket"), mem(64, 0) {
        socket.register_b_transport(this, &BridgeMemory::b_transport);
    }

    void b_transport(tlm::tlm_generic_payload& trans, sc_time&) {
        sc_dt::uint64 a = trans.get_address();
        unsigned len = trans.get_data_length();
        if (a + len > mem.size()) {
            trans.set_response_status(tlm::TLM_ADDRESS_ERROR_RESPONSE);
            return;
        }
        if (trans.get_command() == tlm::TLM_WRITE_COMMAND) {
            std::memcpy(&mem[a], trans.get_data_ptr(), len);
        } else {
            std::memcpy(trans.get_data_ptr(), &mem[a], len);
        }
        trans.set_response_status(tlm::TLM_OK_RESPONSE);
    }
};

int sc_main(int, char*[]) {
    sc_signal<bool> clk, rst, req, wr, ready, error;
    sc_signal<sc_uint<8> > addr;
    sc_signal<sc_uint<32> > wdata, rdata;

    BridgeMemory mem("mem");
    BusToTlmBridge bridge("bridge");
    bridge.socket.bind(mem.socket);
    bridge.clk(clk);
    bridge.rst(rst);
    bridge.req(req);
    bridge.wr(wr);
    bridge.addr(addr);
    bridge.wdata(wdata);
    bridge.rdata(rdata);
    bridge.ready(ready);
    bridge.error(error);

    auto edge = [&](bool RST, bool REQ, bool WR, unsigned ADDR, unsigned WDATA) {
        rst.write(RST);
        req.write(REQ);
        wr.write(WR);
        addr.write(ADDR);
        wdata.write(WDATA);
        clk.write(false);
        sc_start(1, SC_NS);
        clk.write(true);
        sc_start(1, SC_NS);
    };

    edge(true, false, false, 0, 0);
    CHECK_EQ((int)ready.read(), 0);
    CHECK_EQ((int)error.read(), 0);
    CHECK_EQ((unsigned)rdata.read(), 0u);

    edge(false, true, true, 4, 0x11223344);
    CHECK_EQ((int)ready.read(), 1);
    CHECK_EQ((int)error.read(), 0);

    edge(false, false, false, 0, 0);
    CHECK_EQ((int)ready.read(), 0);
    CHECK_EQ((int)error.read(), 0);

    edge(false, true, false, 4, 0);
    CHECK_EQ((int)ready.read(), 1);
    CHECK_EQ((int)error.read(), 0);
    CHECK_EQ_MSG((unsigned)rdata.read(), 0x11223344u, "read after bridge write");

    edge(false, true, false, 62, 0);
    CHECK_EQ((int)ready.read(), 1);
    CHECK_EQ((int)error.read(), 1);

    return CHECK_REPORT();
}
