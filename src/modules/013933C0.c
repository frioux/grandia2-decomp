#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


s32 func_013933C0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    f32 v20;
    f32 v24;
    v8 = (a1 + 0x1a4);
    v14 = 0;
    v18 = 32;
    vC = (v8 + 24);
    v10 = (v8 + 0x498);
    for (; ((u32)vC < v10); vC = (vC + 36)) {
        if (0.0f < M(f32, vC, 0x20)) {
            *(f32 *)vC = (*(f32 *)vC + M(f32, vC, 0xc));
            M(f32, vC, 0x4) = (M(f32, vC, 0x4) + M(f32, vC, 0x10));
            M(f32, vC, 0x8) = (M(f32, vC, 0x8) + M(f32, vC, 0x14));
            M(f32, vC, 0x10) = (M(f32, vC, 0x10) - 0.5f);
            M(s32, vC, 0x18) = ((M(s32, vC, 0x18)) + (M(s32, vC, 0x1c)));
            if (!(!(M(f32, vC, 0x10) < 0.0f) || !(M(f32, vC, 0x4) < 2e+02f))) {
                M(f32, vC, 0x20) = ((M(f32, vC, 0x4) - 1e+02f) / 1e+02f);
            }
        } else {
            if (v14 <= 0) {
                if (!(!((((f32)(syRand())) / 32768.0f) < 0.25f) || (M(s32, a1, 0x1a4) != 1))) {
                    v1C = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
                    v20 = ((M(f32, v8, 0x14) * 0.5f) * (((f32)(syRand())) / 32768.0f));
                    v24 = ((((f32)(syRand())) / 32768.0f) * 12.0f);
                    M(f32, vC, 0xc) = njCos(v1C);
                    M(f32, vC, 0x10) = (((((f32)(syRand())) / 32768.0f) * 6.0f) + 12.0f);
                    M(f32, vC, 0x14) = njSin(v1C);
                    *(f32 *)vC = (M(f32, v8, 0x8) + (M(f32, vC, 0xc) * v20));
                    M(s32, vC, 0x4) = 0;
                    M(f32, vC, 0x8) = (M(f32, v8, 0x10) + (M(f32, vC, 0x14) * v20));
                    M(f32, vC, 0xc) = (M(f32, vC, 0xc) * v24);
                    M(f32, vC, 0x14) = (M(f32, vC, 0x14) * v24);
                    M(s32, vC, 0x18) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
                    M(s32, vC, 0x1c) = ((((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)) + 0x10000) / 30);
                    M(f32, vC, 0x20) = 1.0f;
                    v14 = (v14 + 1);
                    continue;
                }
            }
            v18 = (v18 - 1);
        }
    }
    return v18;
}
