#pragma once
#include <systemc.h>

SC_MODULE(PipelineStage) {
    sc_in<bool> clk, rst;
    sc_in<bool> in_valid;
    sc_out<bool> in_ready;
    sc_in<sc_uint<8> > in_data;
    sc_out<bool> out_valid;
    sc_in<bool> out_ready;
    sc_out<sc_uint<8> > out_data;

    sc_signal<bool> valid_q;
    sc_signal<sc_uint<8> > data_q;

    SC_CTOR(PipelineStage) {
        SC_METHOD(tick);
        sensitive << clk.pos();

        SC_METHOD(comb);
        sensitive << valid_q << data_q << out_ready;
    }

    void tick() {
        const bool can_accept = !valid_q.read() || out_ready.read();
        if (rst.read()) {
            valid_q.write(false);
            data_q.write(0);
        } else if (can_accept) {
            valid_q.write(in_valid.read());
            if (in_valid.read()) {
                data_q.write(in_data.read() + 1);
            }
        }
    }

    void comb() {
        const bool can_accept = !valid_q.read() || out_ready.read();
        in_ready.write(can_accept);
        out_valid.write(valid_q.read());
        out_data.write(data_q.read());
    }
};
