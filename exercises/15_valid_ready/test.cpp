// Test harness for exercise 15. Do not edit.
#include <systemc.h>
#include <solution.h>
#include <check.h>

int sc_main(int, char*[]) {
    sc_signal<bool> clk, rst, in_valid, in_ready, out_valid, out_ready;
    sc_signal<sc_uint<8> > in_data, out_data;

    PipelineStage dut("dut");
    dut.clk(clk);
    dut.rst(rst);
    dut.in_valid(in_valid);
    dut.in_ready(in_ready);
    dut.in_data(in_data);
    dut.out_valid(out_valid);
    dut.out_ready(out_ready);
    dut.out_data(out_data);

    auto edge = [&](bool RST, bool IV, unsigned DIN, bool OR) {
        rst.write(RST);
        in_valid.write(IV);
        in_data.write(DIN);
        out_ready.write(OR);
        sc_start(SC_ZERO_TIME);
        clk.write(false);
        sc_start(1, SC_NS);
        clk.write(true);
        sc_start(1, SC_NS);
    };

    edge(true, false, 0, true);
    CHECK_EQ((int)out_valid.read(), 0);
    CHECK_EQ((unsigned)out_data.read(), 0u);
    CHECK_EQ((int)in_ready.read(), 1);

    edge(false, true, 10, false);
    CHECK_EQ((int)out_valid.read(), 1);
    CHECK_EQ((unsigned)out_data.read(), 11u);
    CHECK_EQ((int)in_ready.read(), 0);

    edge(false, true, 20, false);
    CHECK_EQ((int)out_valid.read(), 1);
    CHECK_EQ((unsigned)out_data.read(), 11u);
    CHECK_EQ((int)in_ready.read(), 0);

    edge(false, true, 20, true);
    CHECK_EQ((int)out_valid.read(), 1);
    CHECK_EQ((unsigned)out_data.read(), 21u);
    CHECK_EQ((int)in_ready.read(), 1);

    edge(false, false, 0, true);
    CHECK_EQ((int)out_valid.read(), 0);
    CHECK_EQ((int)in_ready.read(), 1);

    return CHECK_REPORT();
}
