#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod19ASpawn(s32 a0, s32 a1, f32 a2, f32 a3, f32 a4) {
    s32 v14;
    s32 v18;
    f32 v1C;
    v14 = ((M(s32, a0, 0x118)) + 0x1bb8);
    v18 = 0;
    while (v18 < 0x100) {
        if (*(f32 *)v14 <= 0.0f) break;
        v18 = (v18 + 1);
        v14 = (v14 + 28);
    }
    if (v18 >= 0x100) return;
    *(f32 *)v14 = 1.0f;
    M(f32, v14, 0x4) = a2;
    M(f32, v14, 0x8) = a3;
    M(f32, v14, 0xc) = a4;
    if (!a1) {
        v18 = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
        v1C = (((((f32)(syRand())) / 32768.0f) * 1e+01f) + 1e+01f);
        M(f32, v14, 0x10) = (njSin(v18) * v1C);
        M(f32, v14, 0x18) = (njCos(v18) * v1C);
        M(f32, v14, 0x14) = (((((f32)(syRand())) / 32768.0f) * 1e+01f) + 2e+01f);
    } else {
        v18 = ((s32)(((f32)(((s32)((((double)(atan2f((a2 - M(f32, a0, 0x80)), (a4 - M(f32, a0, 0x88))))) * 65536.0) / 6.283184)) - 0x1800)) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 4096.0f)));
        v1C = (((((f32)(syRand())) / 32768.0f) * 1e+01f) + 1e+01f);
        M(f32, v14, 0x10) = (njSin(v18) * v1C);
        M(f32, v14, 0x18) = (njCos(v18) * v1C);
        M(f32, v14, 0x14) = ((((((f32)(syRand())) / 32768.0f) - 0.5f) * 2e+01f) + 1e+01f);
    }
    M(f32, v14, 0x4) = (M(f32, v14, 0x4) + (M(f32, v14, 0x10) * 2.0f));
    M(f32, v14, 0x8) = (M(f32, v14, 0x8) + M(f32, v14, 0x14));
    M(f32, v14, 0xc) = (M(f32, v14, 0xc) + (M(f32, v14, 0x18) * 2.0f));
}
