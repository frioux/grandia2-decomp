#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod111Spawn(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = ((M(s32, a0, 0x11c)) + 56);
    v8 = 0;
    while (v8 < 16) {
        if (*(s32 *)v4 <= 0) break;
        v8 = (v8 + 1);
        v4 = (v4 + 32);
    }
    if (v8 >= 16) return;
    v8 = M(s32, a0, 0x11c);
    M(f32, v4, 0x8) = (M(f32, v8, 0xc) - (((((f32)(syRand())) / 32768.0f) * M(f32, v8, 0x18)) * 2.0f));
    M(f32, v4, 0xc) = (M(f32, v8, 0x10) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 32.0f));
    M(f32, v4, 0x10) = (M(f32, v8, 0x14) - (((((f32)(syRand())) / 32768.0f) * M(f32, v8, 0x20)) * 2.0f));
    if (*(s32 *)v8 == 3) {
        *(s32 *)v4 = 2;
        M(f32, v4, 0x4) = 3.0f;
        vC = (((s32)((((double)(atan2f(M(f32, v8, 0x18), M(f32, v8, 0x20)))) * 65536.0) / 6.283184)) + 0x4000);
        M(f32, v4, 0x14) = ((njSin(vC) * ((((f32)(syRand())) / 32768.0f) - 0.5f)) * 2e+01f);
        M(f32, v4, 0x18) = (((((f32)(syRand())) / 32768.0f) - 0.4f) * 2e+01f);
        M(f32, v4, 0x1c) = ((njCos(vC) * ((((f32)(syRand())) / 32768.0f) - 0.5f)) * 2e+01f);
    } else {
        *(s32 *)v4 = 1;
        M(f32, v4, 0x4) = 1.0f;
        M(s32, v4, 0x14) = 0;
        M(s32, v4, 0x18) = 0;
        M(s32, v4, 0x1c) = 0;
    }
}
