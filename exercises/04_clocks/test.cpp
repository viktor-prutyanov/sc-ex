// Test harness for exercise 04. Do not edit.
// The clock is driven manually (low, then high) so each call applies exactly
// one rising edge with the inputs already stable — fully deterministic.
#include <systemc.h>
#include <solution.h>
#include <check.h>

int sc_main(int, char*[]) {
    sc_signal<bool>        clk, rst, en, up;
    sc_signal<sc_uint<8> > count;

    Counter dut("dut");
    dut.clk(clk); dut.rst(rst); dut.en(en); dut.up(up); dut.count(count);

    // software model of the expected behaviour
    sc_uint<8> model = 0;
    int step = 0;

    auto cycle = [&](bool RST, bool EN, bool UP) {
        rst.write(RST); en.write(EN); up.write(UP);
        clk.write(false); sc_start(1, SC_NS);   // inputs settle while clk low
        clk.write(true);  sc_start(1, SC_NS);   // rising edge: DUT updates

        if (RST)       model = 0;
        else if (EN)   model = UP ? model + 1 : model - 1;

        std::ostringstream tag; tag << "after step " << step++ << " count";
        tcheck::eq((int)count.read(), (int)model, tag.str());
    };

    cycle(1, 0, 0);              // reset -> 0
    cycle(0, 1, 1);              // +1 -> 1
    cycle(0, 1, 1);              // +1 -> 2
    cycle(0, 1, 1);              // +1 -> 3
    cycle(0, 0, 1);              // disabled -> 3
    cycle(0, 1, 0);              // -1 -> 2
    cycle(0, 1, 0);              // -1 -> 1
    cycle(0, 1, 0);              // -1 -> 0
    cycle(0, 1, 0);              // -1 -> 255 (wrap)
    cycle(0, 1, 1);              // +1 -> 0  (wrap)
    cycle(1, 1, 1);              // reset wins -> 0
    for (int i = 0; i < 5; ++i) cycle(0, 1, 1);   // 1,2,3,4,5

    return CHECK_REPORT();
}
