#include "common.h"

f32 func_00214870(f32);

/* The heading, in the game's angle units, of a direction on the ground. */
void FieldDirectionHeading(f32 *v, s32 *out) {
    f32 x = v[0];
    f32 z = v[2];
    f32 s = func_00214870(x * x + z * z);

    x *= s;
    z *= s;
    if (x > 0.0f) {
        out[1] = (s32)((double)(*(f32 (**)(f32))0x101904)(z) * 65536.0 / 6.283184);
    } else {
        out[1] = (s32)((double)(*(f32 (**)(f32))0x101904)(-z) * 65536.0 / 6.283184) + 0x8000;
    }
}

#define COS(x) (*(f32 (**)(f32))0x10192C)(x)
#define SIN(x) (*(f32 (**)(f32))0x101978)(x)

/* The place at distance r and the given two angles, in degrees. */
void FieldPolarOffset(f32 *out, f32 r, f32 pitch, f32 turn) {
    double a, cp, ct, sp, st, limit;

    a = pitch;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    cp = 0.0;
    limit = 90.0;
    if (a != limit) {
        cp = COS((f32)((double)pitch * 3.141592 / 180.0));
    }
    a = turn;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    ct = a != limit ? COS((f32)((double)turn * 3.141592 / 180.0)) : 0.0;
    a = pitch;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    limit = 180.0;
    sp = a != limit ? SIN((f32)((double)pitch * 3.141592 / 180.0)) : 0.0;
    a = turn;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    limit = 180.0;
    st = a != limit ? SIN((f32)((double)turn * 3.141592 / 180.0)) : 0.0;
    out[0] = (double)r * sp * st;
    out[1] = 0.0f;
    out[2] = (double)r * sp * ct * -1.0;
}
