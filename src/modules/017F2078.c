#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern long long __fixsfdi_m17F(f32);

void func_017F2078(s32 a0) {
    s32 pad4;
    s32 pad8;
    s32 padC;
    f32 v10[4];
    f32 v20[4];
    s32 v30;
    s32 v34;
    s32 pad38;
    s32 pad3C;
    f32 v40[4];
    f32 v50[4];
    u8 v60[0x10];
    f32 v70[4];
    s32 v80;
    s32 pad84;
    s32 pad88;
    s32 pad8C;
    u8 v90[0x10];
    u8 vA0[0x10];
    f32 vB0;
    njPushMatrixEx();
    switch (M(s32, a0, 0x4)) {
    case 1:
        M(f32, a0, 0x264) = *(f32 *)(*(s32 *)a0);
        M(f32, a0, 0x268) = M(f32, *(s32 *)a0, 0x4);
        M(f32, a0, 0x26c) = M(f32, *(s32 *)a0, 0x8);
        break;
    case 2:
    default:
        break;
    }
        v40[0] = (M(f32, a0, 0x264) - ((struct { u8 pad[0x144]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[M(s32, a0, 0x10)].a);
        v40[1] = (M(f32, a0, 0x268) - ((struct { u8 pad[0x148]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[M(s32, a0, 0x10)].a);
        v40[2] = (M(f32, a0, 0x26c) - ((struct { u8 pad[0x14c]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[M(s32, a0, 0x10)].a);
        if (M(s32, a0, 0x10) >= 23) {
            v80 = 0;
        } else {
            v80 = ((M(s32, a0, 0x10)) + 1);
        }
        njUnitMatrix(0);
        if (0.0f <= v40[2]) {
            njRotateY(0, (0x10000 - ((s32)((((double)asinf((v40[0] / njSqrt(((v40[0] * v40[0]) + (v40[2] * v40[2])))))) * 65536.0) / 6.283184))));
            ((struct { u8 pad[132]; struct { s32 a; } e[1]; } *)a0)->e[v80].a = ((s32)((((double)asinf((v40[0] / njSqrt(((v40[0] * v40[0]) + (v40[2] * v40[2])))))) * 65536.0) / 6.283184));
        } else {
            njRotateY(0, (((s32)((((double)asinf((v40[0] / njSqrt(((v40[0] * v40[0]) + (v40[2] * v40[2])))))) * 65536.0) / 6.283184)) + 0x8000));
            ((struct { u8 pad[132]; struct { s32 a; } e[1]; } *)a0)->e[v80].a = (0x8000 - ((s32)((((double)asinf((v40[0] / njSqrt(((v40[0] * v40[0]) + (v40[2] * v40[2])))))) * 65536.0) / 6.283184)));
        }
        njCalcPoint(0, ((u8 *)v40), ((u8 *)v50));
        njCalcVector(0, (a0 + 0x270), ((u8 *)v60));
        njUnitMatrix(0);
        if (0.0f <= v50[2]) {
            njRotateX(0, ((s32)((((double)asinf((v50[1] / njSqrt(((v50[1] * v50[1]) + (v50[2] * v50[2])))))) * 65536.0) / 6.283184)));
            ((struct { u8 pad[36]; struct { s32 a; } e[1]; } *)a0)->e[v80].a = (0x10000 - ((s32)((((double)asinf((v50[1] / njSqrt(((v50[1] * v50[1]) + (v50[2] * v50[2])))))) * 65536.0) / 6.283184)));
        } else {
            njRotateX(0, (0x8000 - ((s32)((((double)asinf((v50[1] / njSqrt(((v50[1] * v50[1]) + (v50[2] * v50[2])))))) * 65536.0) / 6.283184))));
            ((struct { u8 pad[36]; struct { s32 a; } e[1]; } *)a0)->e[v80].a = (((s32)((((double)asinf((v50[1] / njSqrt(((v50[1] * v50[1]) + (v50[2] * v50[2])))))) * 65536.0) / 6.283184)) + 0x8000);
        }
        njCalcPoint(0, ((u8 *)v50), ((u8 *)v40));
        njCalcVector(0, ((u8 *)v60), ((u8 *)v70));
        njUnitMatrix(0);
        if (0.0f <= v70[1]) {
            njRotateZ(0, ((s32)((((double)asinf((v70[0] / njSqrt(((v70[0] * v70[0]) + (v70[1] * v70[1])))))) * 65536.0) / 6.283184)));
            ((struct { u8 pad[228]; struct { s32 a; } e[1]; } *)a0)->e[v80].a = (0x10000 - ((s32)((((double)asinf((v70[0] / njSqrt(((v70[0] * v70[0]) + (v70[1] * v70[1])))))) * 65536.0) / 6.283184)));
        } else {
            njRotateZ(0, (0x8000 - ((s32)((((double)asinf((v70[0] / njSqrt(((v70[0] * v70[0]) + (v70[1] * v70[1])))))) * 65536.0) / 6.283184))));
            ((struct { u8 pad[228]; struct { s32 a; } e[1]; } *)a0)->e[v80].a = (((s32)((((double)asinf((v70[0] / njSqrt(((v70[0] * v70[0]) + (v70[1] * v70[1])))))) * 65536.0) / 6.283184)) + 0x8000);
        }
        njCalcPoint(0, ((u8 *)v40), ((u8 *)v10));
        njCalcVector(0, ((u8 *)v70), ((u8 *)v20));
        v30 = ((s32)((((double)atan2f(v20[1], v20[2])) * 65536.0) / 6.283184));
        v34 = ((s32)((((double)atan2f(v10[1], v10[2])) * 65536.0) / 6.283184));
        if (!(M(s32, a0, 0x8)) || (M(s32, a0, 0x8) == 1)) {
            njUnitMatrix(0);
            if (!(M(s32, a0, 0x8))) {
                M(f32, a0, 0x18) = (M(f32, a0, 0x18) - 2.5f);
                if (M(f32, a0, 0x18) < 2.0f) {
                    M(f32, a0, 0x18) = 2.0f;
                }
                if (v30 > v34) {
                    if (0x8000 < (v30 - v34)) {
                        M(s32, a0, 0x20) = ({ (s32)__fixsfdi_m17F(((1.0f - (((f32)((v30 - v34) - 0x8000)) / 32768.0f)) * -4096.0f)); });
                    } else {
                        M(s32, a0, 0x20) = ({ (s32)__fixsfdi_m17F(((1.0f - (((f32)(0x8000 - (v30 - v34))) / 32768.0f)) * 4096.0f)); });
                    }
                } else if (0x8000 < (v34 - v30)) {
                    M(s32, a0, 0x20) = ({ (s32)__fixsfdi_m17F(((1.0f - (((f32)((v34 - v30) - 0x8000)) / 32768.0f)) * 4096.0f)); });
                } else {
                    M(s32, a0, 0x20) = ({ (s32)__fixsfdi_m17F(((1.0f - (((f32)(0x8000 - (v34 - v30))) / 32768.0f)) * -4096.0f)); });
                }
                njRotateX(0, M(s32, a0, 0x20));
            } else {
                vB0 = ((njDistanceP2P((s32)((u8 *)&((struct { u8 pad[0x144]; struct { u8 b[12]; } e[1]; } *)a0)->e[M(s32, a0, 0x10)]), (a0 + 0x264)) - 2e+01f) / M(f32, a0, 0x18));
                v80 = (v30 - v34);
                if (M(f32, a0, 0x18) < 4e+01f) {
                    M(f32, a0, 0x1c) = (M(f32, a0, 0x1c) + 0.3125f);
                    M(f32, a0, 0x18) = (M(f32, a0, 0x18) + M(f32, a0, 0x1c));
                } else {
                    M(f32, a0, 0x18) = 4e+01f;
                }
                vB0 = (vB0 / 2.0f);
                if (vB0 < 1.0f) {
                    vB0 = 1.0f;
                }
                if (0x8000 < v80) {
                    v80 = (v80 + (-0x10000));
                } else if (v80 < -0x8000) {
                    v80 = (v80 + 0x10000);
                }
                njRotateX(0, ((s32)(((f32)v80) / vB0)));
            }
            njCalcVector(0, ((u8 *)v20), ((u8 *)v90));
            M(s32, a0, 0x10)++;
            if (M(s32, a0, 0x10) >= 24) {
                M(s32, a0, 0x10) = 0;
                v80 = 23;
            } else {
                v80 = ((M(s32, a0, 0x10)) - 1);
            }
            njUnitMatrix(0);
            njRotateZ(0, ((struct { u8 pad[228]; struct { s32 a; } e[1]; } *)a0)->e[M(s32, a0, 0x10)].a);
            njCalcVector(0, ((u8 *)v90), ((u8 *)vA0));
            njUnitMatrix(0);
            njRotateX(0, ((struct { u8 pad[36]; struct { s32 a; } e[1]; } *)a0)->e[M(s32, a0, 0x10)].a);
            njCalcVector(0, ((u8 *)vA0), ((u8 *)v90));
            njUnitMatrix(0);
            njRotateY(0, ((struct { u8 pad[132]; struct { s32 a; } e[1]; } *)a0)->e[M(s32, a0, 0x10)].a);
            njCalcVector(0, ((u8 *)v90), (a0 + 0x270));
            njUnitVector((a0 + 0x270));
            M(f32, a0, 0x270) = (M(f32, a0, 0x270) * M(f32, a0, 0x18));
            M(f32, a0, 0x274) = (M(f32, a0, 0x274) * M(f32, a0, 0x18));
            M(f32, a0, 0x278) = (M(f32, a0, 0x278) * M(f32, a0, 0x18));
            ((struct { u8 pad[0x144]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[M(s32, a0, 0x10)].a = (((struct { u8 pad[0x144]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[v80].a + M(f32, a0, 0x270));
            ((struct { u8 pad[0x148]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[M(s32, a0, 0x10)].a = (((struct { u8 pad[0x148]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[v80].a + M(f32, a0, 0x274));
            ((struct { u8 pad[0x14c]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[M(s32, a0, 0x10)].a = (((struct { u8 pad[0x14c]; struct { f32 a; u8 p[8]; } e[1]; } *)a0)->e[v80].a + M(f32, a0, 0x278));
            M(s32, a0, 0x14)++;
            if (M(s32, a0, 0x14) >= 24) {
                M(s32, a0, 0x14) = 23;
            }
            if (!(M(s32, a0, 0x8))) {
                if (__builtin_fabsf(((f32)(v30 - v34))) < 8192.0f) {
                    M(s32, a0, 0x8)++;
                    M(s32, a0, 0xc) = 0;
                }
            } else if (njDistanceP2P((s32)((u8 *)&((struct { u8 pad[0x144]; struct { u8 b[12]; } e[1]; } *)a0)->e[M(s32, a0, 0x10)]), (a0 + 0x264)) < 2e+01f) {
                M(s32, a0, 0x8)++;
                M(s32, a0, 0xc) = 0;
                switch (M(s32, a0, 0x4)) {
                case 1:
                case 2:
                    break;
                default:
                    break;
                }
            }
        }
    else if (M(s32, a0, 0x8) == 2) {
        M(s32, a0, 0x14)--;
        if (M(s32, a0, 0x14) <= 0) {
            M(s32, a0, 0x4) = 0;
        }
    }
    njPopMatrixEx();
}

