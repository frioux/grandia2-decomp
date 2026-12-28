/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
/* score 120 */
#include "common.h"

double copysign(double, double);
double scalbn(double, s32);
typedef union  {
    double value;
    struct  {
        u32 lsw;
        u32 msw;
    } parts;
} ieee_double_shape_type;
double dpadd(double, double);
double dpmul();
extern double D_003FF7C8;
extern double D_003FF7D0;

double scalbn(double x, s32 n) {
    s32 k;
    s32 hx;
    s32 lx;
    do {
        ieee_double_shape_type ew_u;
        ew_u.value = x;
        hx = ew_u.parts.msw;
        lx = ew_u.parts.lsw;
    }
    while (0);
    k = (hx & 0x7ff00000) >> 20;
    if (k == 0) {
        if ((lx | (hx & 0x7fffffff)) == 0)
            return x;
        x = dpmul(x, 1.80143985094819840000e+16, 0);
        do {
            ieee_double_shape_type gh_u;
            gh_u.value = x;
            hx = gh_u.parts.msw;
        }
        while (0);
        k = ((hx & 0x7ff00000) >> 20) - 54;
        if (n < (-50000))
            return dpmul(x, D_003FF7C8);
    }
    if (k == 0x7ff)
        return dpadd(x, x);
    k = k + n;
    if (k > 0x7fe) {
        double h = D_003FF7D0;
        return dpmul(copysign(h, x), h);
    }
    if (k > 0) {
        do {
            ieee_double_shape_type sh_u;
            sh_u.value = x;
            sh_u.parts.msw = (hx & 0x800fffff) | (k << 20);
            x = sh_u.value;
        }
        while (0);
        return x;
    }
    if (k <= (-54)) {
        if (n > 50000) {
            double h = D_003FF7D0;
            return dpmul(copysign(h, x), h);
        } else {
            double h = D_003FF7C8;
            return dpmul(copysign(h, x), h);
        }
    }
    k += 54;
    do {
        ieee_double_shape_type sh_u;
        sh_u.value = x;
        sh_u.parts.msw = (hx & 0x800fffff) | (k << 20);
        x = sh_u.value;
    }
    while (0);
    return dpmul(x, 5.55111512312578270212e-17);
}
