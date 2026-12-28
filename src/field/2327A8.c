#include "common.h"

extern void func_002147A0(s32, f32 *, f32 *);
extern f32 func_00214870(f32);

void func_002327A8(f32 *out, s32 angle, s32 heading) {
    f32 sinA;
    f32 cosA;
    f32 sinB;
    f32 cosB;
    f32 len;

    if (angle >= 0x3F49) {
        out[0] = 0.0f;
        out[1] = -1.0f;
        out[2] = 0.0f;
    } else if (angle < -0x3F48) {
        out[1] = 1.0f;
        out[0] = 0.0f;
        out[2] = 0.0f;
    } else {
        func_002147A0(angle, &sinA, &cosA);
        func_002147A0(heading, &sinB, &cosB);
        out[0] = sinB * cosA;
        out[2] = cosB * cosA;
        len = func_00214870(out[0] * out[0] + out[2] * out[2]);
        out[1] = -(sinA / cosA) / len;
    }
}
