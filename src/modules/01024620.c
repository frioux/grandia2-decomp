#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod102Spawn(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 152);
    v8 = 0;
    while (v8 < 64) {
        if (M(f32, v4, 0x4) <= 0.0f) break;
        v8 = (v8 + 1);
        v4 = (v4 + 36);
    }
    if (v8 >= 64) return;
    M(f32, v4, 0x4) = 1.0f;
    M(f32, v4, 0x8) = 0.4f;
    M(f32, v4, 0x1c) = (((((f32)(syRand())) / 32768.0f) * 18.0f) + 5.0f);
    *(s32 *)v4 = 0;
    v8 = ((M(s32, a0, 0x118)) + 52);
    M(f32, v4, 0xc) = (M(f32, v8, 0x8) + (njSin(M(s32, v8, 0x20)) * 35.0f));
    M(f32, v4, 0x10) = (M(f32, v8, 0xc) + 8e+01f);
    M(f32, v4, 0x14) = (M(f32, v8, 0x10) + (njCos(M(s32, v8, 0x20)) * 35.0f));
    M(s32, v4, 0x18) = ((s32)(((f32)(M(s32, v8, 0x20))) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 16384.0f)));
    M(s32, v4, 0x20) = 0;
}
