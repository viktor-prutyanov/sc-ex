// Test harness for exercise 14. Do not edit.
#include <systemc.h>
#include <solution.h>
#include <check.h>
#include <fstream>
#include <sstream>
#include <string>

static bool contains(const std::string& text, const std::string& needle) {
    return text.find(needle) != std::string::npos;
}

int sc_main(int, char*[]) {
    sc_signal<bool> clk, rst, en;
    sc_signal<sc_uint<4> > count;

    TraceCounter dut("dut");
    dut.clk(clk);
    dut.rst(rst);
    dut.en(en);
    dut.count(count);

    sc_trace_file* tf = sc_create_vcd_trace_file("build/14_trace_test");
    dut.trace(tf);

    auto edge = [&](bool RST, bool EN) {
        rst.write(RST);
        en.write(EN);
        clk.write(false);
        sc_start(1, SC_NS);
        clk.write(true);
        sc_start(1, SC_NS);
    };

    edge(true, false);
    CHECK_EQ((unsigned)count.read(), 0u);
    edge(false, true);
    CHECK_EQ((unsigned)count.read(), 1u);
    edge(false, true);
    CHECK_EQ((unsigned)count.read(), 2u);
    edge(false, false);
    CHECK_EQ((unsigned)count.read(), 2u);

    sc_close_vcd_trace_file(tf);

    std::ifstream in("build/14_trace_test.vcd");
    std::ostringstream buf;
    buf << in.rdbuf();
    const std::string vcd = buf.str();

    CHECK_TRUE(contains(vcd, " clk "));
    CHECK_TRUE(contains(vcd, " rst "));
    CHECK_TRUE(contains(vcd, " en "));
    CHECK_TRUE(contains(vcd, " count "));
    CHECK_TRUE(contains(vcd, "#1000"));
    return CHECK_REPORT();
}
