/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"

typedef union {
    double value;
    struct {
        u32 lsw;
        u32 msw;
    } parts;
} ieee_double_shape_type;
double copysign(double x, double y) {
    u32 hx, hy;
    double r;
    do { ieee_double_shape_type gh_u; gh_u.value = ( x); (hx) = gh_u.parts.msw; } while (0);
    do { ieee_double_shape_type gh_u; gh_u.value = ( y); (hy) = gh_u.parts.msw; } while (0);
    r = x;
    do { ieee_double_shape_type sh_u; sh_u.value = (r); sh_u.parts.msw = ( (hx & 0x7fffffff) | (hy & 0x80000000)); (r) = sh_u.value; } while (0);
    x = r;
    return x;
}
