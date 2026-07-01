// Test harness for exercise 12. Do not edit.
// Drives the FIFO with a manual clock and checks every output against an
// independent software model of the specified behaviour.
#include <systemc.h>
#include <solution.h>
#include <check.h>

int sc_main(int, char*[]) {
    sc_signal<bool>         clk, rst, wr, rd;
    sc_signal<sc_uint<8> >  din, dout;
    sc_signal<bool>         full, empty;
    sc_signal<sc_uint<3> >  count;

    SyncFifo dut("dut");
    dut.clk(clk); dut.rst(rst); dut.wr(wr); dut.rd(rd);
    dut.din(din); dut.dout(dout); dut.full(full); dut.empty(empty);
    dut.count(count);

    // software model
    const unsigned DEPTH = 4;
    unsigned mem[DEPTH] = {0}, wptr = 0, rptr = 0, cnt = 0, mdout = 0;
    int step = 0;

    auto edge = [&](bool RST, bool WR, bool RD, unsigned DIN) {
        rst.write(RST); wr.write(WR); rd.write(RD); din.write(DIN);
        clk.write(false); sc_start(1, SC_NS);
        clk.write(true);  sc_start(1, SC_NS);

        if (RST) { wptr = rptr = cnt = 0; mdout = 0; }
        else {
            if (RD && cnt > 0) { mdout = mem[rptr]; rptr = (rptr + 1) % DEPTH; --cnt; }
            if (WR && cnt < DEPTH) { mem[wptr] = DIN; wptr = (wptr + 1) % DEPTH; ++cnt; }
        }
        std::ostringstream p; p << "step " << step++ << " ";
        tcheck::eq((unsigned)count.read(), cnt,            p.str() + "count");
        tcheck::eq((int)full.read(),  (int)(cnt == DEPTH), p.str() + "full");
        tcheck::eq((int)empty.read(), (int)(cnt == 0),     p.str() + "empty");
        tcheck::eq((unsigned)dout.read(), mdout,           p.str() + "dout");
    };

    edge(1,0,0,0);                 // reset
    edge(0,1,0,0xA0);              // wr -> 1
    edge(0,1,0,0xA1);              // wr -> 2
    edge(0,1,0,0xA2);              // wr -> 3
    edge(0,1,0,0xA3);              // wr -> 4 (full)
    edge(0,1,0,0xA4);              // wr while full, ignored -> 4
    edge(0,0,1,0);                 // rd -> dout A0, 3
    edge(0,0,1,0);                 // rd -> dout A1, 2
    edge(0,1,1,0xB0);             // simultaneous: rd A2 then wr B0 -> 2
    edge(0,0,1,0);                 // rd -> dout A3, 1
    edge(0,0,1,0);                 // rd -> dout B0, 0 (empty)
    edge(0,0,1,0);                 // rd while empty, ignored, dout holds B0
    edge(0,1,1,0xC0);             // empty: rd ignored, wr B0->? store C0 -> 1
    edge(0,1,0,0xC1);              // wr -> 2
    edge(1,1,1,0xFF);              // reset wins -> 0
    edge(0,1,0,0x55);              // wr -> 1

    return CHECK_REPORT();
}
