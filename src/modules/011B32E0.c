#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod11BSpawn(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = ((M(s32, a0, 0x118)) + 28);
    v8 = (v4 + 44);
    vC = 0;
    while (vC < 16) {
        if (*(s32 *)v8 <= 0) break;
        vC = (vC + 1);
        v8 = (v8 + 36);
    }
    if (vC >= 16) return;
    if (*(s32 *)v4 >= 2) {
        *(s32 *)v8 = 2;
        M(f32, v8, 0x4) = 3.0f;
        M(f32, v8, 0x8) = 1.0f;
        M(f32, v8, 0x18) = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 2e+01f);
        M(f32, v8, 0x1c) = (((((f32)(syRand())) / 32768.0f) - 0.6f) * 2e+01f);
        M(f32, v8, 0x20) = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 2e+01f);
        M(f32, v8, 0xc) = (M(f32, v4, 0xc) - (M(f32, v8, 0x18) * 2.0f));
        M(f32, v8, 0x10) = (M(f32, v4, 0x10) - (M(f32, v8, 0x1c) * 2.0f));
        M(f32, v8, 0x14) = (M(f32, v4, 0x14) - (M(f32, v8, 0x20) * 2.0f));
    } else {
        M(f32, v8, 0xc) = (M(f32, v4, 0xc) - ((((f32)(syRand())) / 32768.0f) * M(f32, v4, 0x18)));
        M(f32, v8, 0x10) = (M(f32, v4, 0x10) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 32.0f));
        M(f32, v8, 0x14) = (M(f32, v4, 0x14) - ((((f32)(syRand())) / 32768.0f) * M(f32, v4, 0x20)));
        *(s32 *)v8 = 1;
        M(f32, v8, 0x4) = 2.0f;
        M(f32, v8, 0x8) = 1.0f;
        M(s32, v8, 0x18) = 0;
        M(s32, v8, 0x1c) = 0;
        M(s32, v8, 0x20) = 0;
    }
}
