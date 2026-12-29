#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlCameraShotPtr[];

void func_01780B80(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    struct { f32 x, y, z, u, v; s32 c; } p[66];
    f32 v650[4];
    s32 v660;
    f32 v664;
    f32 v668;
    f32 v66C;
    f32 v670[4];
    f32 v680;
    s32 pad684;
    s32 pad688;
    s32 pad68C;
    struct { f32 x, y, z, u, v; s32 c; } q[66];
    union { u32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } vCC0;
    v4 = M(s32, a0, 0x14);
    njFogDisable();
    njSetTexture(*(s32 *)v4);
    vC = (v4 + 100);
    v8 = 0;
    for (; v8 < 2; v8 = (v8 + 1), vC = (vC + 36)) {
        if (*(s32 *)vC <= 0) continue;
        njPushMatrixEx();
        njTranslate(0, M(f32, vC, 0xc), M(f32, vC, 0x10), M(f32, vC, 0x14));
        njRotateY(0, M(s32, vC, 0x18));
        njRotateX(0, M(s32, vC, 0x20));
        njRotateY(0, M(s32, vC, 0x1c));
        njScale(0, (M(f32, vC, 0x8) * M(f32, v4, 0x28)), (M(f32, vC, 0x8) * M(f32, v4, 0x28)), (M(f32, vC, 0x8) * M(f32, v4, 0x28)));
        v10 = M(f32, vC, 0x4);
        njCnkSetGaMultiAmbient(v10, v10, v10);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njCnkGaMultiDrawObject(M(s32, v4, 0x4));
        njPopMatrixEx();
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njSetTexture((v4 + 32));
    if (M(s32, v4, 0x2c) > 0) {
        vC = (v4 + 44);
        njPushMatrixEx();
        njTranslate(0, M(f32, vC, 0xc), M(f32, vC, 0x10), M(f32, vC, 0x14));
        njRotateY(0, ((M(s32, *(s32 *)btlCameraShotPtr, 0x30)) + 0x8000));
        njRotateX(0, ((M(s32, *(s32 *)btlCameraShotPtr, 0x2c)) - 0x4000));
        njSetTextureNum(0);
        njDrawTexture3DExStart(1);
        *(s32 *)&v650[0] = 0;
        *(s32 *)&v650[1] = 0;
        v650[2] = -1.0f;
        v8 = 0;
        while (v8 < 33) {
            p[(v8 * 2)].u = p[((v8 * 2) + 1)].u = (((f32)v8) * 0.15625f);
            v8 = (v8 + 1);
        }
        v8 = 0;
        while (v8 < 8) {
            p[0].v = ((M(f32, vC, 0x24) + 1.0f) - (((f32)v8) * 0.125f));
            p[1].v = ((M(f32, vC, 0x24) + 1.0f) - (((f32)(v8 + 1)) * 0.125f));
            v660 = 1;
            while (v660 < 33) {
                p[(v660 * 2)].v = p[0].v;
                p[((v660 * 2) + 1)].v = p[1].v;
                v660 = (v660 + 1);
            }
            v10 = ((njCos((v8 * 0x800)) * M(f32, vC, 0x18)) * M(f32, v4, 0x28));
            v664 = ((njSin((v8 * 0x800)) * M(f32, vC, 0x18)) * M(f32, v4, 0x28));
            v668 = ((njCos(((v8 + 1) * 0x800)) * M(f32, vC, 0x18)) * M(f32, v4, 0x28));
            v66C = ((njSin(((v8 + 1) * 0x800)) * M(f32, vC, 0x18)) * M(f32, v4, 0x28));
            v660 = 0;
            while (v660 < 33) {
                v670[0] = (v10 * njSin((((v660) * 0x800) + M(s32, vC, 0x20))));
                v670[1] = (v10 * njCos((((v660) * 0x800) + M(s32, vC, 0x20))));
                v670[2] = v664;
                p[(v660 * 2)].x = v670[0];
                p[(v660 * 2)].y = v670[1];
                p[(v660 * 2)].z = v670[2];
                njUnitVector(((u8 *)v670));
                v680 = __builtin_fabsf(njInnerProduct(((u8 *)v670), ((u8 *)v650)));
                if (v680 > M(f32, vC, 0x28)) {
                    if ((M(f32, vC, 0x28) + 0.2f) < v680) {
                        v680 = 0.0f;
                    } else {
                        v680 = (v680 * (1.0f - ((v680 - M(f32, vC, 0x28)) * 5.0f)));
                    }
                }
                v680 = (v680 * 1.3333334f);
                if (1.0f < v680) {
                    v680 = 1.0f;
                }
                v680 = (v680 * ((v680 * v680) * v680));
                p[(v660 * 2)].c = ((((u32)((v680 * 4.27819e+09f) * M(f32, vC, 0x4))) & (-0x1000000)) + 0xffffff);
                v670[0] = (v668 * njSin((((v660) * 0x800) + M(s32, vC, 0x20))));
                v670[1] = (v668 * njCos((((v660) * 0x800) + M(s32, vC, 0x20))));
                v670[2] = v66C;
                p[((v660 * 2) + 1)].x = v670[0];
                p[((v660 * 2) + 1)].y = v670[1];
                p[((v660 * 2) + 1)].z = v670[2];
                njUnitVector(((u8 *)v670));
                v680 = __builtin_fabsf(njInnerProduct(((u8 *)v670), ((u8 *)v650)));
                if (v680 > M(f32, vC, 0x28)) {
                    if ((M(f32, vC, 0x28) + 0.2f) < v680) {
                        v680 = 0.0f;
                    } else {
                        v680 = (v680 * (1.0f - ((v680 - M(f32, vC, 0x28)) * 5.0f)));
                    }
                }
                v680 = (v680 * 1.3333334f);
                if (1.0f < v680) {
                    v680 = 1.0f;
                }
                v680 = (v680 * ((v680 * v680) * v680));
                p[((v660 * 2) + 1)].c = ((((u32)((v680 * 4.27819e+09f) * M(f32, vC, 0x4))) & (-0x1000000)) + 0xffffff);
                v660 = (v660 + 1);
            }
            njDrawTexture3DExSetData(((u8 *)p), 66);
            p[0].v = ((M(f32, vC, 0x24) + 1.0f) + (((f32)v8) * 0.125f));
            p[1].v = ((M(f32, vC, 0x24) + 1.0f) + (((f32)(v8 + 1)) * 0.125f));
            v660 = 1;
            while (v660 < 33) {
                p[(v660 * 2)].v = p[0].v;
                p[((v660 * 2) + 1)].v = p[1].v;
                v660 = (v660 + 1);
            }
            v660 = 0;
            while (v660 < 33) {
                v670[0] = (v10 * njSin((((v660) * 0x800) + M(s32, vC, 0x20))));
                v670[1] = (v10 * njCos((((v660) * 0x800) + M(s32, vC, 0x20))));
                v670[2] = (-v664);
                p[(v660 * 2)].z = v670[2];
                njUnitVector(((u8 *)v670));
                v680 = __builtin_fabsf(njInnerProduct(((u8 *)v670), ((u8 *)v650)));
                if (v680 > M(f32, vC, 0x28)) {
                    if ((M(f32, vC, 0x28) + 0.2f) < v680) {
                        v680 = 0.0f;
                    } else {
                        v680 = (v680 * (1.0f - ((v680 - M(f32, vC, 0x28)) * 5.0f)));
                    }
                }
                v680 = (v680 * 1.3333334f);
                if (1.0f < v680) {
                    v680 = 1.0f;
                }
                v680 = (v680 * ((v680 * v680) * v680));
                p[(v660 * 2)].c = ((((u32)((v680 * 4.27819e+09f) * M(f32, vC, 0x4))) & (-0x1000000)) + 0xffffff);
                v670[0] = (v668 * njSin((((v660) * 0x800) + M(s32, vC, 0x20))));
                v670[1] = (v668 * njCos((((v660) * 0x800) + M(s32, vC, 0x20))));
                v670[2] = (-v66C);
                p[((v660 * 2) + 1)].z = v670[2];
                njUnitVector(((u8 *)v670));
                v680 = __builtin_fabsf(njInnerProduct(((u8 *)v670), ((u8 *)v650)));
                if (v680 > M(f32, vC, 0x28)) {
                    if ((M(f32, vC, 0x28) + 0.2f) < v680) {
                        v680 = 0.0f;
                    } else {
                        v680 = (v680 * (1.0f - ((v680 - M(f32, vC, 0x28)) * 5.0f)));
                    }
                }
                v680 = (v680 * 1.3333334f);
                if (1.0f < v680) {
                    v680 = 1.0f;
                }
                v680 = (v680 * ((v680 * v680) * v680));
                p[((v660 * 2) + 1)].c = ((((u32)((v680 * 4.27819e+09f) * M(f32, vC, 0x4))) & (-0x1000000)) + 0xffffff);
                v660 = (v660 + 1);
            }
            njDrawTexture3DExSetData(((u8 *)p), 66);
            v8 = (v8 + 1);
        }
        njDrawTexture3DExEnd();
        njPopMatrixEx();
    }
    v660 = (v4 + 172);
    njSetTextureNum(1);
    njDrawTexture3DExStart(1);
    vC = 0;
    for (; vC < 8; vC = (vC + 1), v660 = (v660 + 44)) {
        if (*(s32 *)v660 <= 0) continue;
        vCC0.w = 0xffffffff;
        vCC0.sb[3] = ((s32)(M(f32, v660, 0x8) * 255.0f));
        v8 = 0;
        while (v8 < 66) {
            q[v8].y = 0;
            q[v8].c = vCC0.w;
            v8 = (v8 + 1);
        }
        v8 = 0;
        while (v8 < 33) {
            q[(v8 * 2)].u = q[((v8 * 2) + 1)].u = (((f32)v8) * 0.15625f);
            q[(v8 * 2)].v = 0.98f;
            q[((v8 * 2) + 1)].v = 0;
            q[(v8 * 2)].x = (M(f32, v660, 0x18) * njSin((v8 * 0x800)));
            q[((v8 * 2) + 1)].x = (M(f32, v660, 0x1c) * njSin((v8 * 0x800)));
            q[(v8 * 2)].z = (M(f32, v660, 0x18) * njCos((v8 * 0x800)));
            q[((v8 * 2) + 1)].z = (M(f32, v660, 0x1c) * njCos((v8 * 0x800)));
            v8 = (v8 + 1);
        }
        njPushMatrixEx();
        njTranslate(0, M(f32, v660, 0xc), M(f32, v660, 0x10), M(f32, v660, 0x14));
        njRotateXYZ(0, M(s32, v660, 0x20), M(s32, v660, 0x24), M(s32, v660, 0x28));
        njScale(0, M(f32, v4, 0x28), M(f32, v4, 0x28), M(f32, v4, 0x28));
        njDrawTexture3DExSetData(((u8 *)q), 66);
        njPopMatrixEx();
    }
    njDrawTexture3DExEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
}
