/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"

s32 *__errno(void);
f32 __ieee754_powf(f32, f32);
s32 finitef(f32);
s32 isnanf(f32);
s32 matherr(void *);
f32 powf(f32, f32);
double rint(double);
struct exception {
    s32 type;
    char *name;
    double arg1;
    double arg2;
    double retval;
    s32 err;
};
double rint(double) __attribute__((const));
s32 finitef(f32) __attribute__((const));
s32 isnanf(f32) __attribute__((const));
f32 dptofp(double);
extern const s32 __fdlib_version;
extern const double __infinity;
f32 powf(f32 x, f32 y) {
    f32 z;
    struct exception exc;

    z = __ieee754_powf(x, y);
    if (__fdlib_version == -1 || isnanf(y)) return z;
    if (isnanf(x)) {
        if (y == 0.0f) {
            exc.type = 1;
            exc.name = STR_003FED18;
            exc.err = 0;
            exc.arg1 = (double)x;
            exc.arg2 = (double)y;
            exc.retval = x;
            if (__fdlib_version == -1 || __fdlib_version == 2) exc.retval = 1.0;
            else if (!matherr(&exc)) {
                *__errno() = 33;
            }
            if (exc.err != 0)
                *__errno() = exc.err;
            return dptofp(exc.retval);
        } else
            return z;
    }
    if (x == 0.0f) {
        if (y == 0.0f) {
            exc.type = 1;
            exc.name = STR_003FED18;
            exc.err = 0;
            exc.arg1 = (double)x;
            exc.arg2 = (double)y;
            exc.retval = 0.0;
            if (__fdlib_version != 0) exc.retval = 1.0;
            else if (!matherr(&exc)) {
                *__errno() = 33;
            }
            if (exc.err != 0)
                *__errno() = exc.err;
            return dptofp(exc.retval);
        }
        if (finitef(y) && y < 0.0f) {
            exc.type = 1;
            exc.name = STR_003FED18;
            exc.err = 0;
            exc.arg1 = (double)x;
            exc.arg2 = (double)y;
            if (__fdlib_version == 0)
                exc.retval = 0.0;
            else
                exc.retval = -__infinity;
            if (__fdlib_version == 2)
                *__errno() = 33;
            else if (!matherr(&exc)) {
                *__errno() = 33;
            }
            if (exc.err != 0)
                *__errno() = exc.err;
            return dptofp(exc.retval);
        }
        return z;
    }
    if (!finitef(z)) {
        if (finitef(x) && finitef(y)) {
            if (isnanf(z)) {
                exc.type = 1;
                exc.name = STR_003FED18;
                exc.err = 0;
                exc.arg1 = (double)x;
                exc.arg2 = (double)y;
                if (__fdlib_version == 0)
                    exc.retval = 0.0;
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
            } else {
                exc.type = 3;
                exc.name = STR_003FED18;
                exc.err = 0;
                exc.arg1 = (double)x;
                exc.arg2 = (double)y;
                if (__fdlib_version == 0) {
                    exc.retval = 3.40282347e+38F;
                    y *= 0.5;
                    if (x < 0.0 && rint(y) != y) exc.retval = -3.40282347e+38F;
                } else {
                    exc.retval = __infinity;
                    y *= 0.5;
                    if (x < 0.0 && rint(y) != y) exc.retval = -__infinity;
                }
                if (__fdlib_version == 2)
                    *__errno() = 34;
                else if (!matherr(&exc)) {
                    *__errno() = 34;
                }
                if (exc.err != 0)
                    *__errno() = exc.err;
                return dptofp(exc.retval);
            }
        }
    }
    if (z == 0.0f && finitef(x) && finitef(y)) {
        exc.type = 4;
        exc.name = STR_003FED18;
        exc.err = 0;
        exc.arg1 = (double)x;
        exc.arg2 = (double)y;
        exc.retval = 0.0;
        if (__fdlib_version == 2)
            *__errno() = 34;
        else if (!matherr(&exc)) {
            *__errno() = 34;
        }
        if (exc.err != 0)
            *__errno() = exc.err;
        return dptofp(exc.retval);
    }
    return z;
}
