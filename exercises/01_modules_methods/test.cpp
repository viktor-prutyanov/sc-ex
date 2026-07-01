// Test harness for exercise 01. Do not edit.
#include <systemc.h>
#include <solution.h>
#include <check.h>

int sc_main(int, char*[]) {
    Squarer s1("s1"); s1.in = 9;
    Squarer s2("s2"); s2.in = -4;
    Squarer s3("s3"); s3.in = 1000000;   // 1e6^2 = 1e12, must not overflow 32-bit

    sc_start();   // run until all processes finish

    CHECK_EQ(s1.out, 81L);
    CHECK_EQ(s2.out, 16L);
    CHECK_EQ(s3.out, 1000000000000L);
    return CHECK_REPORT();
}
