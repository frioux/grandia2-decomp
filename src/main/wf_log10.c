/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"

s32 *__errno(void);
f32 __ieee754_log10f(f32);
s32 isnanf(f32);
f32 log10f(f32);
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
f32 dptofp(double);
double __extendsfdf2(f32) __attribute__((const));
extern double __infinity;
extern s32 __fdlib_version;
f32 log10f(f32 x) {
    f32 z;
    struct exception exc;

    z = __ieee754_log10f(x);
    if (__fdlib_version == -1 || isnanf(x)) return z;
    if (x <= 0.0f) {
        exc.name = STR_003FED08;
        exc.err = 0;
        exc.arg1 = exc.arg2 = __extendsfdf2(x);
        if (__fdlib_version == 0)
            exc.retval = -3.4028234663852886e+38;
        else
            exc.retval = -__infinity;
        if (x == 0.0f) {
            exc.type = 2;
            if (__fdlib_version == 2)
                *__errno() = 34;
            else if (!matherr(&exc)) {
                *__errno() = 33;
            }
        } else {
            exc.type = 1;
            if (__fdlib_version == 2)
                *__errno() = 33;
            else if (!matherr(&exc)) {
                *__errno() = 33;
            }
        }
        if (exc.err != 0)
            *__errno() = exc.err;
        return dptofp(exc.retval);
    } else
        return z;
}
