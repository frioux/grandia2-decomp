#pragma O2
/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

u32 dptoul(double);
double __floatdidf_m17F(s64);
u64 __fixunssfdi_m17F(f32 original_a) {
    double a = original_a;
    double b;
    u64 v;

    if (a < 0)
        return 0;

    b = (a / 4294967296.0);
    v = (u32) dptoul(b);
    v <<= 32;
    {
        double x;
        if ((s64) v >= 0) {
            x = __floatdidf_m17F(v);
        } else {
            x = __floatdidf_m17F((v & 1) | (v >> 1));
            x += x;
        }
        a -= x;
    }
    if (a < 0)
        v -= (u32) dptoul(-a);
    else
        v += (u32) dptoul(a);
    return v;
}
