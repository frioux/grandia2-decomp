/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"

s32 *__errno(void);
f32 __ieee754_logf(f32);
s32 isnanf(f32);
f32 logf(f32);
s32 matherr(void *);
struct exception {
    s32 type;
    char *name;
    double arg1;
    double arg2;
    double retval;
    s32 err;
};
s32 isnanf(f32) __attribute__((const));
double dpsub(double, double);
f32 dptofp(double);
double __extendsfdf2(f32) __attribute__((const));
extern double __infinity;
extern s32 _LIB_VERSION;
f32 logf(f32 x) {
    f32 z;
    struct exception exc;

    z = __ieee754_logf(x);
    if (_LIB_VERSION == -1 || isnanf(x) || x > 0.0f) return z;
    exc.name = STR_003FECF8;
    exc.err = 0;
    exc.arg1 = exc.arg2 = __extendsfdf2(x);
    if (_LIB_VERSION == 0)
        exc.retval = -3.4028234663852886e+38;
    else
        exc.retval = dpsub(0.0, __infinity);
    if (x == 0.0f) {
        exc.type = 2;
        if (_LIB_VERSION == 2)
            *__errno() = 34;
        else if (!matherr(&exc)) {
            *__errno() = 33;
        }
    } else {
        exc.type = 1;
        if (_LIB_VERSION == 2)
            *__errno() = 33;
        else if (!matherr(&exc)) {
            *__errno() = 33;
        }
    }
    if (exc.err != 0)
        *__errno() = exc.err;
    return dptofp(exc.retval);
}
