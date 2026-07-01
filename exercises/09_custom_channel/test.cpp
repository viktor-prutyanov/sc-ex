// Test harness for exercise 09. Do not edit.
#include <systemc.h>
#include <solution.h>
#include <check.h>
#include <vector>

struct Producer : sc_module {
    sc_port<chan_if<int> > out;
    int n;
    SC_HAS_PROCESS(Producer);
    Producer(sc_module_name nm, int n_) : sc_module(nm), n(n_) { SC_THREAD(run); }
    void run() { for (int i = 0; i < n; ++i) out->put(i * 3 + 1); }
};

struct Consumer : sc_module {
    sc_port<chan_if<int> > in;
    std::vector<int>* sink = nullptr;
    SC_HAS_PROCESS(Consumer);
    Consumer(sc_module_name nm) : sc_module(nm) { SC_THREAD(run); }
    void run() { while (true) sink->push_back(in->get()); }
};

int sc_main(int, char*[]) {
    const int N = 8;
    one_slot<int> ch;                 // capacity-1 channel under test
    std::vector<int> got;

    Producer p("p", N);
    Consumer c("c");
    c.sink = &got;
    p.out(ch);
    c.in(ch);

    sc_start();

    CHECK_EQ(got.size(), (size_t)N);
    for (int i = 0; i < N && i < (int)got.size(); ++i) {
        std::ostringstream t; t << "got[" << i << "]";
        tcheck::eq(got[i], i * 3 + 1, t.str());
    }
    return CHECK_REPORT();
}
