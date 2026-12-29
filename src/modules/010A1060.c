#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_010A1060(s32 a0) {
    s32 v4;
    s32 v8;
    f32 vC;
    v4 = ((M(s32, a0, 0x11c)) + 4);
    vC = 0;
    if (*(s32 *)(M(s32, a0, 0x11c)) <= 0) {
        v4 = (v4 + 216);
        vC = 0.5f;
    }
    v8 = 0;
    while (v8 < 6) {
        *(f32 *)v4 = 1.0f;
        M(f32, v4, 0x4) = 0.5f;
        M(f32, v4, 0x14) = (njSin(((s32)((((f32)v8) + vC) * 10922.0f))) * 5.0f);
        M(f32, v4, 0x1c) = (njCos(((s32)((((f32)v8) + vC) * 10922.0f))) * 5.0f);
        M(f32, v4, 0x18) = -1.0f;
        M(f32, v4, 0x8) = (M(f32, a0, 0x80) + (M(f32, v4, 0x14) * 1e+01f));
        M(f32, v4, 0xc) = -2e+01f;
        M(f32, v4, 0x10) = (M(f32, a0, 0x88) + (M(f32, v4, 0x1c) * 1e+01f));
        M(s32, v4, 0x20) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
        v8 = (v8 + 1);
        v4 = (v4 + 36);
    }
}
