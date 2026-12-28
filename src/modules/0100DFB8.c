#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_0100DFB8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 0x13c);
    vC = 0;
    while (vC < 0x100) {
        if (*(f32 *)v8 <= 0.0f) break;
        vC = (vC + 1);
        v8 = (v8 + 32);
    }
    if (vC >= 0x100) return;
    *(f32 *)v8 = (((f32)(syRand())) / 32768.0f);
    *(f32 *)v8 = ((*(f32 *)v8 * *(f32 *)v8) + 0.3f);
    vC = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    v10 = (((((f32)(syRand())) / 32768.0f) * 8e+02f) + 5e+01f);
    M(f32, v8, 0x4) = (v10 * njSin(vC));
    M(f32, v8, 0xc) = (v10 * njCos(vC));
    M(f32, v8, 0x8) = (-2e+01f - ((((f32)(syRand())) / 32768.0f) * 5e+01f));
    M(s32, v8, 0x10) = 0;
    M(s32, v8, 0x14) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(s32, v8, 0x18) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(s32, v8, 0x1c) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
}
