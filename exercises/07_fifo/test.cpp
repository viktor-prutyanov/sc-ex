// Test harness for exercise 07. Do not edit.
#include <systemc.h>
#include <solution.h>
#include <check.h>

int sc_main(int, char*[]) {
    sc_fifo<int> fin(16), fout(16);

    Doubler dut("dut");
    dut.din(fin);
    dut.dout(fout);

    const int N = 5;
    for (int i = 1; i <= N; ++i) fin.nb_write(i * 10);   // 10,20,30,40,50

    sc_start();   // dut drains fin, fills fout, then blocks on empty fin

    CHECK_EQ(fout.num_available(), N);
    for (int i = 1; i <= N; ++i) {
        int v = -1; fout.nb_read(v);
        std::ostringstream t; t << "out #" << i;
        tcheck::eq(v, i * 20, t.str());
    }
    return CHECK_REPORT();
}
