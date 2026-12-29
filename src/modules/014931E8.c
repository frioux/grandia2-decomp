#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod149Spawn4(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    v8 = (a0 + 0x3e1c);
    vC = 0;
    while (vC < 240) {
        if (*(f32 *)v8 <= 0.0f) break;
        vC = (vC + 1);
        v8 = (v8 + 52);
    }
    if (vC >= 240) return;
    *(f32 *)v8 = 1.0f;
    M(f32, v8, 0x10) = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 2e+01f);
    M(f32, v8, 0x14) = (((((f32)(syRand())) / 32768.0f) * 8.0f) + 16.0f);
    M(f32, v8, 0x18) = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 2e+01f);
    M(f32, v8, 0x4) = (*(f32 *)a1 + (M(f32, v8, 0x10) * 5.0f));
    M(f32, v8, 0x8) = M(f32, a1, 0x4);
    M(f32, v8, 0xc) = (M(f32, a1, 0x8) + (M(f32, v8, 0x18) * 5.0f));
    M(s32, v8, 0x1c) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(s32, v8, 0x20) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(s32, v8, 0x24) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(s32, v8, 0x28) = ((s32)((((f32)(syRand())) / 32768.0f) * 4096.0f));
    M(s32, v8, 0x2c) = ((s32)((((f32)(syRand())) / 32768.0f) * 4096.0f));
    M(s32, v8, 0x30) = ((s32)((((f32)(syRand())) / 32768.0f) * 4096.0f));
}
