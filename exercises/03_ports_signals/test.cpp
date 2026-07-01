// Test harness for exercise 03. Do not edit.
#include <systemc.h>
#include <solution.h>
#include <check.h>

int sc_main(int, char*[]) {
    sc_signal<bool> a, b, cin, sum, cout;

    FullAdder fa("fa");
    fa.a(a); fa.b(b); fa.cin(cin);
    fa.sum(sum); fa.cout(cout);

    for (int i = 0; i < 8; ++i) {
        bool A = (i >> 2) & 1, B = (i >> 1) & 1, C = i & 1;
        a.write(A); b.write(B); cin.write(C);
        sc_start(1, SC_NS);   // let the combinational method settle

        int s = A + B + C;
        std::ostringstream tag; tag << "abc=" << A << B << C;
        tcheck::eq((int)sum.read(),  s & 1,        tag.str() + " sum");
        tcheck::eq((int)cout.read(), (s >> 1) & 1, tag.str() + " cout");
    }
    return CHECK_REPORT();
}
