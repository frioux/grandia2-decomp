/* score 15. One copy of the 180 is kept in $s3 where the disc has $s2. */
#include "common.h"

#define COS(x) (*(f32 (**)(f32))0x10192C)(x)
#define SIN(x) (*(f32 (**)(f32))0x101978)(x)

/* The place at distance r and the given two angles, in degrees. */
void func_001DA4A8(f32 *out, f32 r, f32 pitch, f32 turn) {
    double a, cp, ct, sp, st;


    a = pitch;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    cp = 0.0;
    sp = 90.0;
    if (a != 90.0) {
        cp = COS((f32)((double)pitch * 3.141592 / 180.0));
    }
    a = turn;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    ct = a != sp ? COS((f32)((double)turn * 3.141592 / 180.0)) : 0.0;
    a = pitch;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    sp = a != 180.0 ? SIN((f32)((double)pitch * 3.141592 / 180.0)) : 0.0;
    a = turn;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    st = a != 180.0 ? SIN((f32)((double)turn * 3.141592 / 180.0)) : 0.0;
    out[0] = (double)r * sp * st;
    out[1] = 0.0f;
    out[2] = (double)r * sp * ct * -1.0;
}
