// Test harness for exercise 10. Do not edit.
#include <systemc.h>
#include <solution.h>
#include <check.h>

int sc_main(int, char*[]) {
    sc_signal<sc_int<16> > a, b, y;
    sc_signal<sc_uint<2> > op;

    ALU dut("dut");
    dut.a(a); dut.b(b); dut.op(op); dut.y(y);

    struct { int a, b, op; } vec[] = {
        {  10,    3, 0}, {  10,    3, 1}, {  10,    3, 2}, {  10,    3, 3},
        {-100,   50, 0}, {-100,   50, 1}, {0x0F0F, 0x00FF, 2}, {0x0F0F, 0x00FF, 3},
        { 30000, 30000, 0},                 // signed overflow wraps
        {  -1,    -1, 2}, {  -1,     0, 3},
    };

    for (auto& v : vec) {
        a.write(v.a); b.write(v.b); op.write(v.op);
        sc_start(1, SC_NS);

        int exp = 0;
        switch (v.op) {
            case 0: exp = (sc_int<16>)(v.a + v.b); break;
            case 1: exp = (sc_int<16>)(v.a - v.b); break;
            case 2: exp = (sc_int<16>)(v.a & v.b); break;
            case 3: exp = (sc_int<16>)(v.a | v.b); break;
        }
        std::ostringstream t; t << "a=" << v.a << " b=" << v.b << " op=" << v.op;
        tcheck::eq((int)y.read(), exp, t.str());
    }
    return CHECK_REPORT();
}
