#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod187Spawn(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    v4 = ((M(s32, a0, 0x118)) + 0x5e8);
    v8 = 0;
    while (v8 < 64) {
        if (*(f32 *)v4 <= 0.0f) break;
        v8 = (v8 + 1);
        v4 = (v4 + 64);
    }
    if (v8 >= 64) return;
    *(f32 *)v4 = 1.0f;
    M(f32, v4, 0x20) = (((((f32)(syRand())) / 32768.0f) * 12.0f) + 12.0f);
    vC = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    v10 = ((((((f32)(syRand())) / 32768.0f) * 0.2f) + 1.0f) * 5e+02f);
    M(f32, v4, 0x10) = (M(f32, a0, 0x80) + (njSin(vC) * v10));
    M(s32, v4, 0x14) = 0;
    M(f32, v4, 0x18) = (M(f32, a0, 0x88) + (njCos(vC) * v10));
    M(f32, v4, 0x1c) = ((((((f32)(syRand())) / 32768.0f) - 0.5f) * 8.0f) + (njSin(vC) * 3.0f));
    M(f32, v4, 0x24) = ((((((f32)(syRand())) / 32768.0f) - 0.5f) * 8.0f) + (njCos(vC) * 3.0f));
    M(f32, v4, 0x4) = ((((f32)(syRand())) / 32768.0f) + 0.5f);
    M(f32, v4, 0x8) = ((((f32)(syRand())) / 32768.0f) + 0.5f);
    M(f32, v4, 0xc) = ((((f32)(syRand())) / 32768.0f) + 0.5f);
    M(s32, v4, 0x28) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(s32, v4, 0x2c) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(s32, v4, 0x30) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(s32, v4, 0x34) = ((s32)((((f32)(syRand())) / 32768.0f) * 4096.0f));
    M(s32, v4, 0x38) = ((s32)((((f32)(syRand())) / 32768.0f) * 4096.0f));
    M(s32, v4, 0x3c) = ((s32)((((f32)(syRand())) / 32768.0f) * 4096.0f));
}
