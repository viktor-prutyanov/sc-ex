// Tiny self-checking test helper used by every exercise's test harness.
// You do not need to edit or even read this to solve the exercises.
#pragma once
#include <iostream>
#include <string>
#include <sstream>

namespace tcheck {

inline int& failures() { static int f = 0; return f; }
inline int& total()    { static int t = 0; return t; }

template <class A, class B>
inline void eq(const A& got, const B& exp, const std::string& what) {
    ++total();
    std::ostringstream g, e;
    g << got; e << exp;
    if (g.str() != e.str()) {
        ++failures();
        std::cerr << "  [FAIL] " << what
                  << "  (got " << g.str() << ", expected " << e.str() << ")\n";
    } else {
        std::cout << "  [ ok ] " << what << " = " << g.str() << "\n";
    }
}

inline void istrue(bool cond, const std::string& what) {
    ++total();
    if (!cond) { ++failures(); std::cerr << "  [FAIL] " << what << "\n"; }
    else       { std::cout << "  [ ok ] " << what << "\n"; }
}

inline int report() {
    std::cout << "  ----\n  " << (total() - failures()) << "/" << total()
              << " checks passed\n";
    if (failures() == 0) { std::cout << "RESULT: PASS\n"; return 0; }
    std::cout << "RESULT: FAIL (" << failures() << " failed)\n";
    return 1;
}

} // namespace tcheck

// Compare two values (uses operator<< for a readable message).
#define CHECK_EQ(got, exp)  tcheck::eq((got), (exp), #got " == " #exp)
// Same, but with a custom label.
#define CHECK_EQ_MSG(got, exp, msg)  tcheck::eq((got), (exp), (msg))
// Assert a boolean condition.
#define CHECK_TRUE(cond)    tcheck::istrue((cond), #cond)
// Print summary and yield the process exit code (0 = PASS).
#define CHECK_REPORT()      tcheck::report()
