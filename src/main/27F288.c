/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"
#pragma cc 991111-01

struct exception {
    s32 type;
    char *name;
    double arg1;
    double arg2;
    double retval;
    s32 err;
};
s32 *__errno(void);
s32 isnanf(f32) __attribute__((const));
s32 finitef(f32) __attribute__((const));
s32 matherr(struct exception *);
f32 dptofp(double);
double __extendsfdf2(f32) __attribute__((const));
extern double __infinity;
extern s32 _LIB_VERSION;
f32 func_0027E748(f32) __attribute__((const));
f32 __ieee754_coshf(f32);

f32 coshf(f32 x) {
    f32 z;
    struct exception exc;

    z = __ieee754_coshf(x);
    if (_LIB_VERSION == -1 || isnanf(x)) return z;
    if (func_0027E748(x) > 8.9415985107e+01f) {
        exc.type = 3;
        exc.name = STR_003FECC0;
        exc.err = 0;
        exc.arg1 = exc.arg2 = __extendsfdf2(x);
        if (_LIB_VERSION == 0)
            exc.retval = 3.4028234663852886e+38;
        else
            exc.retval = __infinity;
        if (_LIB_VERSION == 2)
            *__errno() = 34;
        else if (!matherr(&exc)) {
            *__errno() = 34;
        }
        if (exc.err != 0)
            *__errno() = exc.err;
        return dptofp(exc.retval);
    } else
        return z;
}
