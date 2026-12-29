/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"

s32 *__errno(void);
f32 __ieee754_fmodf(f32, f32);
f32 fmodf(f32, f32);
s32 isnanf(f32);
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
extern s32 __fdlib_version;
f32 fmodf(f32 x, f32 y) {
    f32 z;
    struct exception exc;

    z = __ieee754_fmodf(x, y);
    if (__fdlib_version == -1 || isnanf(y) || isnanf(x)) return z;
    if (y == 0.0f) {
        exc.type = 1;
        exc.name = STR_003FECE8;
        exc.err = 0;
        exc.arg1 = (double)x;
        exc.arg2 = (double)y;
        if (__fdlib_version == 0)
            exc.retval = x;
        else
            exc.retval = 0.0 / 0.0;
        if (__fdlib_version == 2)
            *__errno() = 33;
        else if (!matherr(&exc)) {
            *__errno() = 33;
        }
        if (exc.err != 0)
            *__errno() = exc.err;
        return dptofp(exc.retval);
    } else
        return z;
}
