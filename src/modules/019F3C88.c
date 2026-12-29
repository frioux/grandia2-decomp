#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_019F3C88(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    s32 v1C;
    f32 v20;
    f32 v24;
    f32 v28;
    v4 = ((M(s32, a0, 0x11c)) + 0x980);
    v8 = 0;
    while (v8 < 64) {
        if (*(f32 *)v4 <= 0.0f) break;
        v8 = (v8 + 1);
        v4 = (v4 + 28);
    }
    if (v8 >= 65) return;
    *(f32 *)v4 = 1.0f;
    v8 = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    v10 = (njSin(v8) * 1e+02f);
    v14 = (njCos(v8) * 1e+02f);
    v18 = 0;
    v1C = 69;
    BtlUnitCalcModelPoints(a0, ((u8 *)&v10), 1);
    M(f32, v4, 0x4) = v10;
    M(f32, v4, 0x8) = v14;
    M(f32, v4, 0xc) = v18;
    v10 = 0.0f;
    v14 = 0.0f;
    v18 = 0.0f;
    BtlUnitCalcModelPoints(a0, ((u8 *)&v10), 1);
    v20 = (M(f32, v4, 0x4) - v10);
    v24 = (M(f32, v4, 0x8) - v14);
    v28 = (M(f32, v4, 0xc) - v18);
    njUnitVector(((u8 *)&v20));
    M(f32, v4, 0x10) = ((v20 * 4e+01f) * (((((f32)(syRand())) / 32768.0f) * 0.5f) + 0.5f));
    M(f32, v4, 0x14) = ((v24 * 4e+01f) * (((((f32)(syRand())) / 32768.0f) * 0.5f) + 0.5f));
    M(f32, v4, 0x18) = ((v28 * 4e+01f) * (((((f32)(syRand())) / 32768.0f) * 0.5f) + 0.5f));
}
