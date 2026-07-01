// Test harness for exercise 02. Do not edit.
#include <systemc.h>
#include <solution.h>
#include <check.h>

int sc_main(int, char*[]) {
    Pulser p("p");

    sc_start(45, SC_NS);                 // ticks at 10,20,30,40
    CHECK_EQ(p.ticks, 4);
    CHECK_EQ(sc_time_stamp(), sc_time(45, SC_NS));

    sc_start(60, SC_NS);                 // now at 105 ns: +6 (ticks 50..100)
    CHECK_EQ(p.ticks, 10);

    // Subtlety: an event scheduled exactly at the END time of sc_start is NOT
    // processed in this call -- it is deferred to the next one.
    sc_start(5, SC_NS);                  // now at 110 ns: tick@110 deferred
    CHECK_EQ(p.ticks, 10);

    sc_start(5, SC_NS);                  // now at 115 ns: tick@110 now fires
    CHECK_EQ(p.ticks, 11);

    return CHECK_REPORT();
}
