#pragma once
#include <systemc.h>

// Implement the PipelineStage described in README.md.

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
        // TODO: update valid_q/data_q on reset and accepted transfers.
    }

    void comb() {
        // TODO: drive in_ready, out_valid, and out_data.
    }
};
