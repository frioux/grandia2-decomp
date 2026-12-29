/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"

extern const s32 __fdlib_version;

s32 *__errno(void);
s32 isnan(double);
s32 matherr(void *);
double __ieee754_sqrt(double);
double sqrt(double);
struct exception {
    s32 type;
    char *name;
    double arg1;
    double arg2;
    double retval;
    s32 err;
};
s32 isnan(double) __attribute__((const));
double sqrt(double x) {
    double z;
    struct exception exc;

    z = __ieee754_sqrt(x);
    if (__fdlib_version == -1 || isnan(x)) return z;
    if (x < 0.0) {
        exc.type = 1;
        exc.name = STR_003FEC98;
        exc.err = 0;
        exc.arg1 = exc.arg2 = x;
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
        return exc.retval;
    } else
        return z;
}
