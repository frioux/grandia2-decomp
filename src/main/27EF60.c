/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"

s32 *__errno(void);
f32 __ieee754_acosf(f32);
f32 func_0027EF60(f32);
f32 func_0027E748(f32);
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
f32 func_0027E748(f32) __attribute__((const));
s32 isnanf(f32) __attribute__((const));
f32 dptofp(double);
double __extendsfdf2(f32) __attribute__((const));
extern s32 _LIB_VERSION;
f32 func_0027EF60(f32 x) {
    f32 z;
    struct exception exc;

    z = __ieee754_acosf(x);
    if (_LIB_VERSION == -1 || isnanf(x)) return z;
    if (func_0027E748(x) > 1.0f) {
        exc.type = 1;
        exc.name = STR_003FECA8;
        exc.err = 0;
        exc.arg1 = exc.arg2 = __extendsfdf2(x);
        exc.retval = 0.0;
        if (_LIB_VERSION == 2)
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
