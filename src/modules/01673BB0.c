#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod167Spawn(s32, f32, f32, f32);
extern s32 func_01672868(s32, f32, f32, f32);
extern s32 FxMod167Spawn2(s32, f32, f32, f32, s32);

void func_01673BB0(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
    f32 v10[4];
    s32 v20;
    s32 v24;
    s32 v28;
    s32 v2C;
    s32 v30;
    s32 pad34;
    s32 pad38;
    s32 pad3C;
    f32 v40[4];
    f32 v50[4];
    f32 v60[4];
    u8 v70[0x10];
    u8 v80[0x10];
    f32 v90;
    s32 v94;
    v40[0] = (M(f32, a1, 0x24) - M(f32, a1, 0x18));
    v40[1] = (M(f32, a1, 0x28) - M(f32, a1, 0x1c));
    v40[2] = (M(f32, a1, 0x2c) - M(f32, a1, 0x20));
    njUnitMatrix(0);
    if (0.0f <= v40[2]) {
        v2C = ((s32)((((double)(asinf((v40[0] / njSqrt(((v40[0] * v40[0]) + (v40[2] * v40[2]))))))) * 65536.0) / 6.283184));
    } else {
        v2C = (0x8000 - ((s32)((((double)(asinf((v40[0] / njSqrt(((v40[0] * v40[0]) + (v40[2] * v40[2]))))))) * 65536.0) / 6.283184)));
    }
    njRotateY(0, (0x10000 - v2C));
    njCalcPoint(0, ((u8 *)v40), ((u8 *)v50));
    njCalcVector(0, (a1 + 48), ((u8 *)v10));
    njUnitMatrix(0);
    if (0.0f <= v50[2]) {
        v28 = (0x10000 - ((s32)((((double)(asinf((v50[1] / njSqrt(((v50[1] * v50[1]) + (v50[2] * v50[2]))))))) * 65536.0) / 6.283184)));
    } else {
        v28 = (((s32)((((double)(asinf((v50[1] / njSqrt(((v50[1] * v50[1]) + (v50[2] * v50[2]))))))) * 65536.0) / 6.283184)) + 0x8000);
    }
    njRotateX(0, (0x10000 - v28));
    njCalcPoint(0, ((u8 *)v50), ((u8 *)v40));
    njCalcVector(0, ((u8 *)v10), ((u8 *)v60));
    njUnitMatrix(0);
    if (0.0f <= v60[1]) {
        v30 = (0x10000 - ((s32)((((double)(asinf((v60[0] / njSqrt(((v60[0] * v60[0]) + (v60[1] * v60[1]))))))) * 65536.0) / 6.283184)));
    } else {
        v30 = (((s32)((((double)(asinf((v60[0] / njSqrt(((v60[0] * v60[0]) + (v60[1] * v60[1]))))))) * 65536.0) / 6.283184)) + 0x8000);
    }
    njRotateZ(0, (0x10000 - v30));
    njCalcPoint(0, ((u8 *)v40), ((u8 *)v50));
    njCalcVector(0, ((u8 *)v60), ((u8 *)v10));
    v24 = ((s32)((((double)(atan2f(v50[1], v50[2]))) * 65536.0) / 6.283184));
    v20 = ((s32)((((double)(atan2f(v10[1], v10[2]))) * 65536.0) / 6.283184));
    if (!(M(s32, a1, 0x4)) || (M(s32, a1, 0x4) == 1)) {
        njUnitMatrix(0);
        if (!(M(s32, a1, 0x4))) {
            M(f32, a1, 0xc) = (M(f32, a1, 0xc) - 2.0833333f);
            if (M(f32, a1, 0xc) < 8.0f) {
                M(f32, a1, 0xc) = 8.0f;
            }
            if (v20 > v24) {
                if (0x8000 < (v20 - v24)) {
                    M(s32, a1, 0x10) = ((M(s32, a1, 0x10)) + ((s32)((1.0f - (((f32)((v20 - v24) - 0x8000)) / 32768.0f)) * -192.0f)));
                } else {
                    M(s32, a1, 0x10) = ((M(s32, a1, 0x10)) + ((s32)((1.0f - (((f32)(0x8000 - (v20 - v24))) / 32768.0f)) * 192.0f)));
                }
            } else if (0x8000 < (v24 - v20)) {
                M(s32, a1, 0x10) = ((M(s32, a1, 0x10)) + ((s32)((1.0f - (((f32)((v24 - v20) - 0x8000)) / 32768.0f)) * 192.0f)));
            } else {
                M(s32, a1, 0x10) = ((M(s32, a1, 0x10)) + ((s32)((1.0f - (((f32)(0x8000 - (v24 - v20))) / 32768.0f)) * -192.0f)));
            }
            if (M(s32, a1, 0x10) >= 0x1001) {
                M(s32, a1, 0x10) = 0x1000;
            } else if (M(s32, a1, 0x10) < -0x1000) {
                M(s32, a1, 0x10) = -0x1000;
            }
            njRotateX(0, M(s32, a1, 0x10));
        } else {
            v90 = ((njDistanceP2P((a1 + 24), (a1 + 36)) - 25.0f) / M(f32, a1, 0xc));
            v94 = (v20 - v24);
            M(f32, a1, 0xc) = (M(f32, a1, 0xc) + 2.0833333f);
            if (5e+01f < M(f32, a1, 0xc)) {
                M(f32, a1, 0xc) = 5e+01f;
            }
            v90 = (v90 / 2.0f);
            if (v90 < 1.0f) {
                v90 = 1.0f;
            }
            if (0x8000 < v94) {
                v94 = (v94 + (-0x10000));
            } else if (v94 < -0x8000) {
                v94 = (v94 + 0x10000);
            }
            njRotateX(0, ((s32)(((f32)v94) / v90)));
        }
        njCalcVector(0, ((u8 *)v10), ((u8 *)v70));
        njUnitMatrix(0);
        njRotateZ(0, v30);
        njCalcVector(0, ((u8 *)v70), ((u8 *)v80));
        njUnitMatrix(0);
        njRotateX(0, v28);
        njCalcVector(0, ((u8 *)v80), ((u8 *)v70));
        njUnitMatrix(0);
        njRotateY(0, v2C);
        njCalcVector(0, ((u8 *)v70), (a1 + 48));
        njUnitVector((a1 + 48));
        M(f32, a1, 0x30) = (M(f32, a1, 0x30) * M(f32, a1, 0xc));
        M(f32, a1, 0x34) = (M(f32, a1, 0x34) * M(f32, a1, 0xc));
        M(f32, a1, 0x38) = (M(f32, a1, 0x38) * M(f32, a1, 0xc));
        M(f32, a1, 0x18) = (M(f32, a1, 0x18) + M(f32, a1, 0x30));
        M(f32, a1, 0x1c) = (M(f32, a1, 0x1c) + M(f32, a1, 0x34));
        M(f32, a1, 0x20) = (M(f32, a1, 0x20) + M(f32, a1, 0x38));
        if (!(M(s32, a1, 0x4))) {
            if (__builtin_fabsf(((f32)(v20 - v24))) <= 6144.0f) {
                M(s32, a1, 0x4)++;
                M(s32, a1, 0x8) = 0;
            }
        } else if ((njDistanceP2P((a1 + 24), (a1 + 36)) <= 25.0f)) {
            if (*(s32 *)a1 == 1) {
                FxMod167Spawn(a0, M(f32, a1, 0x18), M(f32, a1, 0x1c), M(f32, a1, 0x20));
            } else {
                func_01672868(a0, M(f32, a1, 0x18), M(f32, a1, 0x1c), M(f32, a1, 0x20));
            }
            M(s32, a1, 0x4)++;
            M(s32, a1, 0x8) = 0;
        }
        if (((((f32)(syRand())) / 32768.0f) < 0.15f)) {
            FxMod167Spawn2(a0, (M(f32, a1, 0x18) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 3e+01f)), (M(f32, a1, 0x1c) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 3e+01f)), (M(f32, a1, 0x20) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 3e+01f)), 0);
        }
    } else if (M(s32, a1, 0x4) == 2) {
        M(s32, a1, 0x8)++;
        if (M(s32, a1, 0x8) >= 24) {
            PointTrailFree(M(s32, a1, 0x14));
            *(s32 *)a1 = 0;
        }
        if (((((f32)(syRand())) / 32768.0f) < 0.2f)) {
            FxMod167Spawn2(a0, M(f32, a1, 0x18), 0.0f, M(f32, a1, 0x20), 2);
        }
    }
}
