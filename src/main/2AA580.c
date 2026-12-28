/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

s64 __fixunsdfdi(double);
u32 dptoul(double);
s64 __fixunsdfdi(double a) {
    double b;
    u64 v;

    if (a < 0)
        return 0;

    b = (a / 4294967296.0);
    v = (u32) dptoul(b);
    v <<= 32;
    a -= (double) v;
    if (a < 0)
        v -= (u32) dptoul(-a);
    else
        v += (u32) dptoul(a);
    return v;
}
