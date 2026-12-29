/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"
#include "fdlibm.h"
#pragma oldas

double copysign(double, double);
double scalbn(double, s32);
extern double __scalbn_tiny;
extern double __scalbn_huge;
double scalbn(double x, s32 n) {
    s32 k, hx, lx;
    EXTRACT_WORDS(hx, lx, x);
    k = (hx & 0x7ff00000) >> 20;
    if (k == 0) {
        if ((lx | (hx & 0x7fffffff)) == 0) return x;
        x = x * (1.80143985094819840000e+16);
        GET_HIGH_WORD(hx, x);
        k = ((hx & 0x7ff00000) >> 20) - 54;
        if (n < -50000) return x * __scalbn_tiny;
    }
    if (k == 0x7ff) return x + x;
    k = k + n;
    if (k > 0x7fe) { double h = __scalbn_huge; return copysign(h, x) * h; }
    if (k > 0) {
        SET_HIGH_WORD(x, (hx & 0x800fffff) | (k << 20));
        return x;
    }
    if (k <= -54) {
        if (n > 50000)
            { double h = __scalbn_huge; return copysign(h, x) * h; }
        else
            { double h = __scalbn_tiny; return copysign(h, x) * h; }
    }
    k += 54;
    SET_HIGH_WORD(x, (hx & 0x800fffff) | (k << 20));
    return x * (5.55111512312578270212e-17);
}
