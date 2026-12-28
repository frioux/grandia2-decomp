#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

s32 func_011C0F90(s32 a0, s32 a1, s32 a2, f32 a3) {
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    s32 v20;
    s32 v24;
    f32 v28;
    f32 v2C;
    v10 = ((*(s32 *)btlUnitsPtr) + ((M(s32, a0, 0x58)) * 0x254));
    v1C = 32;
    v20 = 0;
    v14 = (a1 + 28);
    v18 = (a1 + 0x49c);
    while (((u32)v14 < v18)) {
        if (0.0f < M(f32, v14, 0x20)) {
            *(f32 *)v14 = (*(f32 *)v14 + M(f32, v14, 0xc));
            M(f32, v14, 0x4) = (M(f32, v14, 0x4) + M(f32, v14, 0x10));
            M(f32, v14, 0x8) = (M(f32, v14, 0x8) + M(f32, v14, 0x14));
            M(f32, v14, 0x10) = (M(f32, v14, 0x10) - 0.5f);
            M(s32, v14, 0x18) = ((M(s32, v14, 0x18)) + (M(s32, v14, 0x1c)));
            if (((M(f32, v14, 0x10) < 0.0f) && (M(f32, v14, 0x4) < 7e+01f))) {
                M(f32, v14, 0x20) = ((M(f32, v14, 0x4) - 2e+01f) / 5e+01f);
            }
        } else if (v20 < a2) {
            v24 = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
            v28 = M(f32, v10, 0x70);
            v2C = (((((f32)(syRand())) / 32768.0f) * 5.0f) * a3);
            M(f32, v14, 0xc) = njCos(v24);
            M(f32, v14, 0x10) = ((((((f32)(syRand())) / 32768.0f) * 4.0f) + 8.0f) * a3);
            M(f32, v14, 0x14) = njSin(v24);
            *(f32 *)v14 = (M(f32, a1, 0x10) + (M(f32, v14, 0xc) * v28));
            M(s32, v14, 0x4) = 0;
            M(f32, v14, 0x8) = (M(f32, a1, 0x18) + (M(f32, v14, 0x14) * v28));
            M(f32, v14, 0xc) = (M(f32, v14, 0xc) * v2C);
            M(f32, v14, 0x14) = (M(f32, v14, 0x14) * v2C);
            M(s32, v14, 0x18) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
            M(s32, v14, 0x1c) = ((((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)) + 0x10000) / 30);
            M(f32, v14, 0x20) = 1.0f;
            v20 = (v20 + 1);
        } else {
            v1C = (v1C - 1);
        }
        v14 = (v14 + 36);
    }
    return v1C;
}
