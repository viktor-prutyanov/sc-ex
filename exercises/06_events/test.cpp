// Test harness for exercise 06. Do not edit.
#include <systemc.h>
#include <solution.h>
#include <check.h>

int sc_main(int, char*[]) {
    Handshake dut("dut");

    sc_start();   // runs until both processes are blocked / finished

    int expected[] = {0, 1, 4, 9, 16};
    CHECK_EQ(dut.received.size(), 5u);
    for (size_t i = 0; i < dut.received.size() && i < 5; ++i) {
        std::ostringstream t; t << "received[" << i << "]";
        tcheck::eq(dut.received[i], expected[i], t.str());
    }
    return CHECK_REPORT();
}
