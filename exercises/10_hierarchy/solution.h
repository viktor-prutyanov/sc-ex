#pragma once
#include <systemc.h>

// Implement the four leaf modules and the ALU described in README.md.

SC_MODULE(Adder) {
    sc_in<sc_int<16> > a, b;
    sc_out<sc_int<16> > y;
    SC_CTOR(Adder) {
        SC_METHOD(comb);
        sensitive << a;
        sensitive << b;
    }
    void comb() {
        // TODO: add a and b.
        y.write(0);
    }
};

SC_MODULE(Subtractor) {
    sc_in<sc_int<16> > a, b;
    sc_out<sc_int<16> > y;
    SC_CTOR(Subtractor) {
        SC_METHOD(comb);
        sensitive << a;
        sensitive << b;
    }
    void comb() {
        // TODO: subtract b from a.
        y.write(0);
    }
};

SC_MODULE(AndOp) {
    sc_in<sc_int<16> > a, b;
    sc_out<sc_int<16> > y;
    SC_CTOR(AndOp) {
        SC_METHOD(comb);
        sensitive << a;
        sensitive << b;
    }
    void comb() {
        // TODO: bitwise and.
        y.write(0);
    }
};

SC_MODULE(OrOp) {
    sc_in<sc_int<16> > a, b;
    sc_out<sc_int<16> > y;
    SC_CTOR(OrOp) {
        SC_METHOD(comb);
        sensitive << a;
        sensitive << b;
    }
    void comb() {
        // TODO: bitwise or.
        y.write(0);
    }
};

SC_MODULE(ALU) {
    sc_in<sc_int<16> >  a, b;
    sc_in<sc_uint<2> >  op;
    sc_out<sc_int<16> > y;

    Adder       u_add;
    Subtractor  u_sub;
    AndOp       u_and;
    OrOp        u_or;

    sc_signal<sc_int<16>> y0, y1, y2, y3;

    SC_CTOR(ALU) : u_add("u_add"),
                   u_sub("u_sub"),
                   u_and("u_and"),
                   u_or("u_or")
    {
        u_add.a.bind(a);
        u_add.b.bind(b);
        u_add.y.bind(y0);

        u_sub.a.bind(a);
        u_sub.b.bind(b);
        u_sub.y.bind(y1);

        u_and.a.bind(a);
        u_and.b.bind(b);
        u_and.y.bind(y2);

        u_or.a.bind(a);
        u_or.b.bind(b);
        u_or.y.bind(y3);

        SC_METHOD(comb);

        sensitive << op;
        sensitive << y0 << y1 << y2 << y3;
    }

    void comb() {
        // TODO: select the requested leaf result based on op.
        (void)op;
        y.write(0);
    }
};
