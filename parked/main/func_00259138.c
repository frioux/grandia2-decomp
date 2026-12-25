#include "common.h"

extern s32 func_00268EE8(s32, f32 *, s32);

void func_00259138(f32 *out, s32 b) {
    f32 t[4];

    if (func_00268EE8(0x2000, t, b) != 0) {
        out[0] = t[0];
        out[3] = t[3];
        out[1] = t[1];
        out[2] = t[2];
    } else {
        out[3] = 0.0f;
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
    }
}
