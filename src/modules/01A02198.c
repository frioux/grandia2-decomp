#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod19FSpawn2(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 100);
    vC = 0;
    while (vC < 16) {
        if (*(s32 *)v8 <= 0) break;
        vC = (vC + 1);
        v8 = (v8 + 32);
    }
    if (vC >= 16) return;
    M(s32, v8, 0x4) = 0;
    M(s32, v8, 0x8) = 0;
    *(s32 *)v8 = ((s32)(((((f32)(syRand())) / 32768.0f) * 6e+01f) + 2e+01f));
    M(f32, v8, 0xc) = ((((((f32)(syRand())) / 32768.0f) * 0.2f) + 1.0f) * 2.5e+02f);
    M(f32, v8, 0x10) = M(f32, v8, 0x14) = 1.0f;
    M(s32, v8, 0x18) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(s32, v8, 0x1c) = ((s32)(((((f32)(syRand())) / 32768.0f) + 0.1f) * 768.0f));
}
