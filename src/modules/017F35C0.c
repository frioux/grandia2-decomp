#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;


void func_017F35C0(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    f32 v30[4];
    u8 v40[0x10];
    f32 v50[4];
    v10 = 0;
    while (v10 < 8) {
        if (!(M(s32, a0, 0x4))) break;
        v10 = (v10 + 1);
        a0 = (a0 + 0x27c);
    }
    if (v10 >= 8) return;
    v20[0] = (*(f32 *)a1 - *(f32 *)a2);
    v20[1] = (M(f32, a1, 0x4) - M(f32, a2, 0x4));
    v20[2] = (M(f32, a1, 0x8) - M(f32, a2, 0x8));
    njPushMatrixEx();
    njUnitMatrix(0);
    if (0.0f <= v20[2]) {
        njRotateY(0, (0x10000 - ((s32)((((double)(asinf((v20[0] / njSqrt(((v20[0] * v20[0]) + (v20[2] * v20[2]))))))) * 65536.0) / 6.283184))));
        M(s32, a0, 0x84) = ((s32)((((double)(asinf((v20[0] / njSqrt(((v20[0] * v20[0]) + (v20[2] * v20[2]))))))) * 65536.0) / 6.283184));
    } else {
        njRotateY(0, (((s32)((((double)(asinf((v20[0] / njSqrt(((v20[0] * v20[0]) + (v20[2] * v20[2]))))))) * 65536.0) / 6.283184)) + 0x8000));
        M(s32, a0, 0x84) = (0x8000 - ((s32)((((double)(asinf((v20[0] / njSqrt(((v20[0] * v20[0]) + (v20[2] * v20[2]))))))) * 65536.0) / 6.283184)));
    }
    njCalcPoint(0, ((u8 *)v20), ((u8 *)v30));
    njCalcVector(0, a3, ((u8 *)v40));
    njUnitMatrix(0);
    if (0.0f <= v30[2]) {
        njRotateX(0, ((s32)((((double)(asinf((v30[1] / njSqrt(((v30[1] * v30[1]) + (v30[2] * v30[2]))))))) * 65536.0) / 6.283184)));
        M(s32, a0, 0x24) = (0x10000 - ((s32)((((double)(asinf((v30[1] / njSqrt(((v30[1] * v30[1]) + (v30[2] * v30[2]))))))) * 65536.0) / 6.283184)));
    } else {
        njRotateX(0, (0x8000 - ((s32)((((double)(asinf((v30[1] / njSqrt(((v30[1] * v30[1]) + (v30[2] * v30[2]))))))) * 65536.0) / 6.283184))));
        M(s32, a0, 0x24) = (((s32)((((double)(asinf((v30[1] / njSqrt(((v30[1] * v30[1]) + (v30[2] * v30[2]))))))) * 65536.0) / 6.283184)) + 0x8000);
    }
    njCalcVector(0, ((u8 *)v40), ((u8 *)v50));
    njUnitMatrix(0);
    if (0.0f <= v50[1]) {
        njRotateZ(0, ((s32)((((double)(asinf((v50[0] / njSqrt(((v50[0] * v50[0]) + (v50[1] * v50[1]))))))) * 65536.0) / 6.283184)));
        M(s32, a0, 0xe4) = (0x10000 - ((s32)((((double)(asinf((v50[0] / njSqrt(((v50[0] * v50[0]) + (v50[1] * v50[1]))))))) * 65536.0) / 6.283184)));
    } else {
        njRotateZ(0, (0x8000 - ((s32)((((double)(asinf((v50[0] / njSqrt(((v50[0] * v50[0]) + (v50[1] * v50[1]))))))) * 65536.0) / 6.283184))));
        M(s32, a0, 0xe4) = (((s32)((((double)(asinf((v50[0] / njSqrt(((v50[0] * v50[0]) + (v50[1] * v50[1]))))))) * 65536.0) / 6.283184)) + 0x8000);
    }
    njPopMatrixEx();
    *(s32 *)a0 = a1;
    M(s32, a0, 0x4) = 2;
    M(s32, a0, 0x8) = 0;
    M(s32, a0, 0xc) = 0;
    M(s32, a0, 0x10) = 0;
    M(s32, a0, 0x14) = 0;
    M(f32, a0, 0x18) = 4e+01f;
    M(s32, a0, 0x1c) = 0;
    M(s32, a0, 0x20) = 0;
    M(Block12, a0, 0x144) = *(Block12 *)a2;
    M(Block12, a0, 0x264) = *(Block12 *)a1;
    M(Block12, a0, 0x270) = *(Block12 *)a3;
}
