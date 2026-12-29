/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"
#include "fdlibm.h"

double copysign(double x, double y) {
    u32 hx, hy;
    double r;
    GET_HIGH_WORD(hx, x);
    GET_HIGH_WORD(hy, y);
    r = x;
    SET_HIGH_WORD(r, (hx & 0x7fffffff) | (hy & 0x80000000));
    x = r;
    return x;
}
