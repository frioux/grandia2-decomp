#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01062710(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    f32 v14;
    f32 v18;
    v4 = ((M(s32, a0, 0x118)) + 144);
    v8 = ((M(s32, a0, 0x118)) + 36);
    vC = 0;
    while (vC < 64) {
        if (*(f32 *)v4 <= 0.0f) break;
        vC = (vC + 1);
        v4 = (v4 + 32);
    }
    if (vC >= 64) return;
    *(f32 *)v4 = 1.0f;
    M(f32, v4, 0x4) = (((((f32)(syRand())) / 32768.0f) * 0.7f) + 0.3f);
    M(s32, v4, 0x14) = 0;
    M(s32, v4, 0x18) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(s32, v4, 0x1c) = ((s32)(((((f32)(syRand())) / 32768.0f) * 16384.0f) - 8192.0f));
    v10 = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 8e+01f);
    v14 = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 4e+01f);
    v18 = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 8e+01f);
    if (((((f32)(syRand())) / 32768.0f) < 0.2f)) {
        v10 = (v10 + M(f32, v8, 0x24));
        vC = M(s32, v8, 0x20);
    } else {
        v10 = (v10 + M(f32, v8, 0x24));
        vC = M(s32, v8, 0x20);
    }
    njPushMatrixEx();
    njUnitMatrix(0);
    njTranslate(0, M(f32, v8, 0xc), M(f32, v8, 0x10), M(f32, v8, 0x14));
    njRotateXYZ(0, 0, ((M(s32, v8, 0x1c)) + vC), ((s32)(njCos(((M(s32, v8, 0x8)) * 0x200)) * 5.12e+03f)));
    njCalcPoint(0, ((u8 *)&v10), (v4 + 8));
    njPopMatrixEx();
}
