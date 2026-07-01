// Test harness for exercise 13. Do not edit.
#include <systemc.h>
#include <solution.h>
#include <check.h>

int sc_main(int, char*[]) {
    DeltaProbe dut("dut");

    sc_start();

    CHECK_EQ_MSG(dut.before_delta, 0, "first immediate read sees old value");
    CHECK_EQ_MSG(dut.after_delta, 7, "first delta update commits value");
    CHECK_EQ_MSG(dut.after_second_write, 7, "second immediate read sees previous value");
    CHECK_EQ_MSG(dut.after_second_delta, 9, "second delta update commits value");
    CHECK_EQ(sc_time_stamp(), SC_ZERO_TIME);
    return CHECK_REPORT();
}
