#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod149Spawn(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = (a0 + 0x21c);
    v8 = 0;
    while (v8 < 32) {
        if (*(f32 *)v4 <= 0.0f) break;
        v8 = (v8 + 1);
        v4 = (v4 + 32);
    }
    if (v8 >= 32) return;
    *(f32 *)v4 = 0.05f;
    M(f32, v4, 0x10) = -4.0f;
    M(s32, v4, 0x14) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(f32, v4, 0x18) = (((((f32)(syRand())) / 32768.0f) * 4.0f) + 6.0f);
    M(f32, v4, 0x4) = (M(f32, a0, 0x4) + ((njSin(M(s32, v4, 0x14)) * 1e+02f) * (((f32)(syRand())) / 32768.0f)));
    M(f32, v4, 0x8) = (((((f32)(syRand())) / 32768.0f) * 32.0f) + 4e+01f);
    M(f32, v4, 0xc) = (M(f32, a0, 0xc) + ((njCos(M(s32, v4, 0x14)) * 1e+02f) * (((f32)(syRand())) / 32768.0f)));
    M(f32, v4, 0x1c) = 1.0f;
}
