#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


s32 func_011C3890(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    f32 v20;
    v8 = (a1 + 0x1a4);
    v14 = 0;
    v18 = 0x100;
    vC = (v8 + 0x498);
    v10 = (v8 + 0x3098);
    while ((u32)vC < v10) {
        (*(s32 *)vC)++;
        if (*(s32 *)vC < 48) {
            if (M(f32, vC, 0x4) < 1.0f) {
                M(f32, vC, 0x4) = (M(f32, vC, 0x4) + 0.1f);
            }
            if (*(s32 *)vC >= 36) {
                M(f32, vC, 0x4) = njCos(((((*(s32 *)vC) - 12) * 0x4000) / 12));
            }
            M(f32, vC, 0x8) = (((((f32)(*(s32 *)vC)) / 48.0f) * 0.5f) + 1.0f);
        } else if (!(!(v14 < 4) || (M(s32, a1, 0x1a4) != 1))) {
            *(s32 *)vC = -1;
            M(s32, vC, 0x4) = 0;
            M(f32, vC, 0x8) = 1.0f;
            M(s32, vC, 0xc) = ((((u32)((((f32)syRand()) / 32768.0f) * 4.0f)) * 4) | 51);
            M(s32, vC, 0x10) = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
            v1C = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
            v20 = ((M(f32, v8, 0x14) * 0.6f) * (((f32)syRand()) / 32768.0f));
            M(f32, vC, 0x14) = (M(f32, v8, 0x8) + (njCos(v1C) * v20));
            M(s32, vC, 0x18) = 0;
            M(f32, vC, 0x1c) = (M(f32, v8, 0x10) + (njSin(v1C) * v20));
            M(f32, vC, 0x20) = ((njCos(v1C) * M(f32, v8, 0x14)) * 0.4f);
            M(f32, vC, 0x24) = (((((f32)syRand()) / 32768.0f) * 1e+02f) + 6e+01f);
            M(f32, vC, 0x28) = ((njSin(v1C) * M(f32, v8, 0x14)) * 0.4f);
            v14 = (v14 + 1);
        } else {
            v18 = (v18 - 1);
        }
        vC = (vC + 44);
    }
    return v18;
}
