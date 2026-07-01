// Test harness for exercise 05. Do not edit.
#include <systemc.h>
#include <solution.h>
#include <check.h>

static unsigned rev16(unsigned v) {
    unsigned r = 0;
    for (int i = 0; i < 16; ++i) if ((v >> i) & 1u) r |= 1u << (15 - i);
    return r;
}

int sc_main(int, char*[]) {
    sc_signal<sc_uint<16> > x, y, sum, rev;
    sc_signal<bool>         bit3;
    sc_signal<sc_uint<8> >  lowbyte;
    sc_signal<sc_uint<32> > concat;

    BitOps dut("dut");
    dut.x(x); dut.y(y); dut.sum(sum); dut.bit3(bit3);
    dut.lowbyte(lowbyte); dut.concat(concat); dut.rev(rev);

    unsigned vec[][2] = {{0xABCD, 0x1234}, {0xFFFF, 0x0001}, {0x0008, 0x0000},
                         {0x8000, 0xFFFF}, {0x0000, 0x0000}, {0x1357, 0x2468}};

    for (auto& v : vec) {
        unsigned X = v[0], Y = v[1];
        x.write(X); y.write(Y);
        sc_start(1, SC_NS);

        std::ostringstream t; t << std::hex << "x=" << X << " y=" << Y << " ";
        tcheck::eq((unsigned)sum.read(),     (X + Y) & 0xFFFFu, t.str() + "sum");
        tcheck::eq((int)bit3.read(),         (int)((X >> 3) & 1u), t.str() + "bit3");
        tcheck::eq((unsigned)lowbyte.read(), X & 0xFFu, t.str() + "lowbyte");
        tcheck::eq((unsigned)concat.read(),  (X << 16) | Y, t.str() + "concat");
        tcheck::eq((unsigned)rev.read(),     rev16(X), t.str() + "rev");
    }
    return CHECK_REPORT();
}
