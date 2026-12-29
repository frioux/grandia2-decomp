#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01036CA0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    f32 v14;
    f32 v18;
    s32 v1C;
    s32 v20;
    s32 v24;
    f32 v28;
    f32 v2C;
    s32 v30;
    v4 = ((M(s32, a0, 0x118)) + 40);
    v8 = M(s32, M(s32, a0, 0x118), 0x24);
    if (M(s32, M(s32, a0, 0x118), 0x24) == 1) {
        vC = 0;
        while (vC < 128) {
            if (*(f32 *)v4 <= 0.0f) break;
            vC = (vC + 1);
            v4 = (v4 + 28);
        }
        if (vC >= 128) return;
        *(f32 *)v4 = 1.0f;
        v10 = v18 = 0.0f;
        v14 = 4e+01f;
        v1C = 19;
        BtlUnitCalcModelPoints(a0, ((u8 *)&v10), 1);
        M(f32, v4, 0x4) = v10;
        M(f32, v4, 0x8) = v14;
        M(f32, v4, 0xc) = v18;
        M(f32, v4, 0x10) = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 2.0f);
        M(f32, v4, 0x14) = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 2.0f);
        M(f32, v4, 0x18) = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 2.0f);
        return;
    }
    v20 = ((M(s32, a0, 0x118)) + 0xe28);
    v24 = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    v28 = njSin((((s32)((((double)(atan2f(M(f32, v20, 0x14), M(f32, v20, 0x1c)))) * 65536.0) / 6.283184)) + 0x4000));
    v2C = njCos((((s32)((((double)(atan2f(M(f32, v20, 0x14), M(f32, v20, 0x1c)))) * 65536.0) / 6.283184)) + 0x4000));
    vC = 8;
    while (vC > 0) {
        v30 = 0;
        while (v30 < 128) {
            if (*(f32 *)v4 <= 0.0f) break;
            v30 = (v30 + 1);
            v4 = (v4 + 28);
        }
        if (v30 >= 128) break;
        *(f32 *)v4 = 1.0f;
        M(f32, v4, 0x4) = M(f32, v20, 0x8);
        M(f32, v4, 0x8) = M(f32, v20, 0xc);
        M(f32, v4, 0xc) = M(f32, v20, 0x10);
        M(f32, v4, 0x14) = (njCos(((vC * 0x2000) + v24)) * 5.0f);
        M(f32, v4, 0x10) = (njSin(((vC * 0x2000) + v24)) * 5.0f);
        M(f32, v4, 0x18) = (M(f32, v4, 0x10) * v2C);
        M(f32, v4, 0x10) = (M(f32, v4, 0x10) * v28);
        vC = (vC - 1);
    }
}
