#pragma once
#include <systemc.h>

SC_MODULE(SyncFifo) {
    sc_in<bool>         clk, rst, wr, rd;
    sc_in<sc_uint<8> >  din;
    sc_out<sc_uint<8> > dout;
    sc_out<bool>        full, empty;
    sc_out<sc_uint<3> > count;

    static const unsigned DEPTH = 4;
    sc_uint<8> mem[DEPTH];
    unsigned   wptr = 0, rptr = 0, cnt = 0;

    SC_CTOR(SyncFifo) {
        SC_METHOD(tick);
        sensitive << clk.pos();
    }

    void tick() {
        if (rst.read()) {
            wptr = rptr = cnt = 0;
            dout.write(0);
        } else {
            // read first
            if (rd.read() && cnt > 0) {
                dout.write(mem[rptr]);
                rptr = (rptr + 1) % DEPTH;
                --cnt;
            }
            // then write (sees the freed slot if a read just happened)
            if (wr.read() && cnt < DEPTH) {
                mem[wptr] = din.read();
                wptr = (wptr + 1) % DEPTH;
                ++cnt;
            }
        }
        full.write(cnt == DEPTH);
        empty.write(cnt == 0);
        count.write(cnt);
    }
};
