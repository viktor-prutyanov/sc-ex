// Test harness for exercise 08. Do not edit.
// Manual clocking for determinism; an independent software model of the
// "101" detector defines the expected output.
#include <systemc.h>
#include <solution.h>
#include <check.h>

int sc_main(int, char*[]) {
    sc_signal<bool> clk, rst, din, det;

    SeqDetector dut("dut");
    dut.clk(clk); dut.rst(rst); dut.din(din); dut.det(det);

    // reference model
    enum { M0, M1, M2 } ms = M0;
    int step = 0;

    auto edge = [&](bool RST, bool D) {
        rst.write(RST); din.write(D);
        clk.write(false); sc_start(1, SC_NS);
        clk.write(true);  sc_start(1, SC_NS);

        bool match = false;
        if (RST) { ms = M0; }
        else switch (ms) {
            case M0: ms = D ? M1 : M0; break;
            case M1: ms = D ? M1 : M2; break;
            case M2: if (D) { match = true; ms = M1; } else ms = M0; break;
        }
        std::ostringstream t; t << "cycle " << step++ << " det";
        tcheck::eq((int)det.read(), (int)match, t.str());
    };

    edge(1, 0);                              // reset
    int stream[] = {1,1,0,1, 0,1,0,1, 0,0,1, 1,0,1};
    for (int b : stream) edge(0, b);

    return CHECK_REPORT();
}
