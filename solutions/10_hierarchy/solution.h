#pragma once
#include <systemc.h>

SC_MODULE(Adder) {
    sc_in<sc_int<16> > a, b;
    sc_out<sc_int<16> > y;
    SC_CTOR(Adder) { SC_METHOD(comb); sensitive << a << b; }
    void comb() { y.write(a.read() + b.read()); }
};

SC_MODULE(Subtractor) {
    sc_in<sc_int<16> > a, b;
    sc_out<sc_int<16> > y;
    SC_CTOR(Subtractor) { SC_METHOD(comb); sensitive << a << b; }
    void comb() { y.write(a.read() - b.read()); }
};

SC_MODULE(AndOp) {
    sc_in<sc_int<16> > a, b;
    sc_out<sc_int<16> > y;
    SC_CTOR(AndOp) { SC_METHOD(comb); sensitive << a << b; }
    void comb() { y.write(a.read() & b.read()); }
};

SC_MODULE(OrOp) {
    sc_in<sc_int<16> > a, b;
    sc_out<sc_int<16> > y;
    SC_CTOR(OrOp) { SC_METHOD(comb); sensitive << a << b; }
    void comb() { y.write(a.read() | b.read()); }
};

SC_MODULE(ALU) {
    sc_in<sc_int<16> >  a, b;
    sc_in<sc_uint<2> >  op;
    sc_out<sc_int<16> > y;

    Adder      u_add;
    Subtractor u_sub;
    AndOp      u_and;
    OrOp       u_or;
    sc_signal<sc_int<16> > s_add, s_sub, s_and, s_or;

    SC_CTOR(ALU)
        : u_add("u_add"), u_sub("u_sub"), u_and("u_and"), u_or("u_or") {
        u_add.a(a); u_add.b(b); u_add.y(s_add);
        u_sub.a(a); u_sub.b(b); u_sub.y(s_sub);
        u_and.a(a); u_and.b(b); u_and.y(s_and);
        u_or.a(a);  u_or.b(b);  u_or.y(s_or);

        SC_METHOD(mux);
        sensitive << op << s_add << s_sub << s_and << s_or;
    }

    void mux() {
        switch ((int)op.read()) {
            case 0:  y.write(s_add.read()); break;
            case 1:  y.write(s_sub.read()); break;
            case 2:  y.write(s_and.read()); break;
            default: y.write(s_or.read());  break;
        }
    }
};
