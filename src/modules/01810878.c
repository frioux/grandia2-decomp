#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 UtilWorldToScreenSlot[];
extern u8 BtlDrawSprite2DAspectSlot[];
extern u8 btlFrameCountPtr[];
extern u8 btlCameraShotPtr[];
extern u8 D_018147C0[];
extern u8 D_018147C6[];

void func_01810878(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10[4];
    f32 v20[4];
    f32 v30[4];
    s32 v40;
    s32 v44;
    u16 v48;
    u8 pad4A;
    u8 pad4B;
    f32 v4C;
    f32 v50;
    f32 v54;
    f32 v58;
    f32 v5C;
    f32 v60[4];
    f32 v70;
    s32 v74;
    s32 v78;
    s32 v7C;
    f32 v80[4];
    f32 v90[4];
    f32 vA0;
    s32 vA4;
    s32 vA8;
    s32 vAC;
    f32 vB0[4];
    Point3ColTexAlloc(((u8 *)v10), 34);
    if (*(s32 *)a0 == 1) {
        vC = 0;
        while (vC < 17) {
            *(u32 *)((vC * 8) + v10[1]) = 0xffffffff;
            M(s8, ((vC * 8) + v10[1]), 0x3) = ((15 - (M(s32, a0, 0x4))) * 16);
            *(f32 *)((vC * 24) + v10[0]) = (M(f32, a0, 0x8) + ((M(f32, a0, 0x14) * 4.0f) * njSin(((vC * 0x1000) + (M(s32, a0, 0x1c))))));
            M(f32, ((vC * 24) + v10[0]), 0x4) = (M(f32, a0, 0xc) + 2.0f);
            M(f32, ((vC * 24) + v10[0]), 0x8) = (M(f32, a0, 0x10) + ((M(f32, a0, 0x14) * 4.0f) * njCos(((vC * 0x1000) + (M(s32, a0, 0x1c))))));
            vC = (vC + 1);
        }
        vC = 0;
        while (vC < 17) {
            *(u32 *)(((vC * 8) + v10[1]) + 4) = 0xffffffff;
            M(s8, (((vC * 8) + v10[1]) + 4), 0x3) = ((15 - (M(s32, a0, 0x4))) * 8);
            *(f32 *)(((vC * 24) + v10[0]) + 12) = (M(f32, a0, 0x8) + ((M(f32, a0, 0x14) * 3.0f) * njSin(((vC * 0x1000) + (M(s32, a0, 0x1c))))));
            M(f32, (((vC * 24) + v10[0]) + 12), 0x4) = (M(f32, a0, 0xc) + 2.0f);
            M(f32, (((vC * 24) + v10[0]) + 12), 0x8) = (M(f32, a0, 0x10) + ((M(f32, a0, 0x14) * 3.0f) * njCos(((vC * 0x1000) + (M(s32, a0, 0x1c))))));
            vC = (vC + 1);
        }
        (*(s32 (**)(s32, s32, s32))njDrawTriangle3DSlot)(((u8 *)v10), 32, 98);
    }
    njSetTexture((a1 + 112));
    njSetTextureNum(0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njFogDisable();
    v30[0] = (M(f32, *(s32 *)btlCameraShotPtr, 0x14) - M(f32, *(s32 *)btlCameraShotPtr, 0x20));
    v30[1] = (M(f32, *(s32 *)btlCameraShotPtr, 0x18) - M(f32, *(s32 *)btlCameraShotPtr, 0x24));
    v30[2] = (M(f32, *(s32 *)btlCameraShotPtr, 0x1c) - M(f32, *(s32 *)btlCameraShotPtr, 0x28));
    njUnitVector(((u8 *)v30));
    v8 = 0;
    while (v8 < 4) {
        v40 = v10[2];
        v44 = v10[1];
        v48 = (v8 * 64);
        vC = 0;
        while (vC < 17) {
            *(*(s16 **)&v40)++ = (vC * 16);
            *(*(s16 **)&v40)++ = v48;
            *(*(s16 **)&v40)++ = (vC * 16);
            *(*(s16 **)&v40)++ = (v48 + 64);
            *(*(u32 **)&v44)++ = 0xffffffff;
            *(*(u32 **)&v44)++ = 0xffffffff;
            vC = (vC + 1);
        }
        v44 = v10[0];
        v4C = (njCos(((s32)(((f32)(v8 * 0x1000)) * M(f32, a0, 0x18)))) * M(f32, a0, 0x14));
        v50 = (njSin(((s32)(((f32)(v8 * 0x1000)) * M(f32, a0, 0x18)))) * M(f32, a0, 0x14));
        v54 = (njCos(((s32)(((f32)((v8 + 1) * 0x1000)) * M(f32, a0, 0x18)))) * M(f32, a0, 0x14));
        v58 = (njSin(((s32)(((f32)((v8 + 1) * 0x1000)) * M(f32, a0, 0x18)))) * M(f32, a0, 0x14));
        vC = 0;
        while (vC < 17) {
            v20[0] = (v4C * njSin(((vC * 0x1000) + (M(s32, a0, 0x1c)))));
            v20[1] = v50;
            v20[2] = (v4C * njCos(((vC * 0x1000) + (M(s32, a0, 0x1c)))));
            *(*(f32 **)&v44)++ = (M(f32, a0, 0x8) + v20[0]);
            *(*(f32 **)&v44)++ = (M(f32, a0, 0xc) + v50);
            *(*(f32 **)&v44)++ = (M(f32, a0, 0x10) + v20[2]);
            njUnitVector(((u8 *)v20));
            v5C = __builtin_fabsf(njInnerProduct(((u8 *)v20), ((u8 *)v30)));
            if (0.75f < v5C) {
                M(s8, ((vC * 8) + v10[1]), 0x3) = ((s32)(M(f32, a0, 0x18) * 255.0f));
            } else {
                v5C = (v5C / 0.75f);
                v5C = (v5C * v5C);
                v5C = (v5C * (v5C * v5C));
                M(s8, ((vC * 8) + v10[1]), 0x3) = ((s32)((M(f32, a0, 0x18) * 255.0f) * v5C));
            }
            v20[0] = (v54 * njSin(((vC * 0x1000) + (M(s32, a0, 0x1c)))));
            v20[1] = v58;
            v20[2] = (v54 * njCos(((vC * 0x1000) + (M(s32, a0, 0x1c)))));
            *(*(f32 **)&v44)++ = (M(f32, a0, 0x8) + v20[0]);
            *(*(f32 **)&v44)++ = (M(f32, a0, 0xc) + v58);
            *(*(f32 **)&v44)++ = (M(f32, a0, 0x10) + v20[2]);
            njUnitVector(((u8 *)v20));
            v5C = __builtin_fabsf(njInnerProduct(((u8 *)v20), ((u8 *)v30)));
            if (0.75f < v5C) {
                M(s8, (((vC * 8) + v10[1]) + 4), 0x3) = ((s32)(M(f32, a0, 0x18) * 255.0f));
            } else {
                v5C = ((f32)(((double)v5C) / 0.75));
                v5C = (v5C * v5C);
                v5C = (v5C * (v5C * v5C));
                M(s8, (((vC * 8) + v10[1]) + 4), 0x3) = ((s32)((M(f32, a0, 0x18) * 255.0f) * v5C));
            }
            vC = (vC + 1);
        }
        njDrawTriangle3D(((u8 *)v10), 32, 0x80000062);
        v8 = (v8 + 1);
    }
    njSetTextureNum(1);
    v8 = 0;
    while (v8 < 4) {
        *(u32 *)((v8 * 4) + v10[1]) = 0xffffffff;
        M(s8, ((v8 * 4) + v10[1]), 0x3) = ((s32)(M(f32, a0, 0x18) * 128.0f));
        v8 = (v8 + 1);
    }
    *(s16 *)v10[2] = 0;
    M(s16, v10[2], 0x2) = 1;
    *(s16 *)(v10[2] + 4) = 255;
    M(s16, (v10[2] + 4), 0x2) = 1;
    *(s16 *)(v10[2] + 8) = 0;
    M(s16, (v10[2] + 8), 0x2) = 255;
    *(s16 *)(v10[2] + 12) = 255;
    M(s16, (v10[2] + 12), 0x2) = 255;
    v5C = (njCos(0) * M(f32, a0, 0x14));
    if (((*(s32 *)(*(s32 *)btlFrameCountPtr)) & 15) < 8) {
        v58 = ((njSin(((s32)(M(f32, a0, 0x18) * 4096.0f))) * M(f32, a0, 0x14)) * ((((f32)((*(s32 *)(*(s32 *)btlFrameCountPtr)) & 7)) * 0.05f) + 1.2f));
    } else {
        v58 = ((njSin(((s32)(M(f32, a0, 0x18) * 4096.0f))) * M(f32, a0, 0x14)) * (1.6f - (((f32)((*(s32 *)(*(s32 *)btlFrameCountPtr)) & 7)) * 0.05f)));
    }
    v8 = 0;
    while (v8 < 16) {
        *(f32 *)v10[0] = (M(f32, a0, 0x8) + ((v5C * 1.2f) * njSin(((v8 * 0x1000) + (M(s32, a0, 0x1c))))));
        M(f32, v10[0], 0x4) = (M(f32, a0, 0xc) + v58);
        M(f32, v10[0], 0x8) = (M(f32, a0, 0x10) + ((v5C * 1.2f) * njCos(((v8 * 0x1000) + (M(s32, a0, 0x1c))))));
        *(f32 *)(v10[0] + 12) = (M(f32, a0, 0x8) + ((v5C * 1.2f) * njSin((((v8 + 1) * 0x1000) + (M(s32, a0, 0x1c))))));
        M(f32, (v10[0] + 12), 0x4) = (M(f32, a0, 0xc) + v58);
        M(f32, (v10[0] + 12), 0x8) = (M(f32, a0, 0x10) + ((v5C * 1.2f) * njCos((((v8 + 1) * 0x1000) + (M(s32, a0, 0x1c))))));
        *(f32 *)(v10[0] + 24) = (M(f32, a0, 0x8) + (njSin(((v8 * 0x1000) + (M(s32, a0, 0x1c)))) * v5C));
        M(f32, (v10[0] + 24), 0x4) = (M(f32, a0, 0xc) + 0.0f);
        M(f32, (v10[0] + 24), 0x8) = (M(f32, a0, 0x10) + (njCos(((v8 * 0x1000) + (M(s32, a0, 0x1c)))) * v5C));
        *(f32 *)(v10[0] + 36) = (M(f32, a0, 0x8) + (njSin((((v8 + 1) * 0x1000) + (M(s32, a0, 0x1c)))) * v5C));
        M(f32, (v10[0] + 36), 0x4) = (M(f32, a0, 0xc) + 0.0f);
        M(f32, (v10[0] + 36), 0x8) = (M(f32, a0, 0x10) + (njCos((((v8 + 1) * 0x1000) + (M(s32, a0, 0x1c)))) * v5C));
        njDrawTriangle3D(((u8 *)v10), 2, 0x80000062);
        v8 = (v8 + 1);
    }
    njSetTextureNum(2);
    *(f32 *)v10[0] = (M(f32, a0, 0x8) + -1e+03f);
    M(f32, v10[0], 0x4) = 0.05f;
    M(f32, v10[0], 0x8) = (M(f32, a0, 0x10) + -1e+03f);
    *(f32 *)(v10[0] + 12) = (M(f32, a0, 0x8) + 1e+03f);
    M(f32, (v10[0] + 12), 0x4) = 0.05f;
    M(f32, (v10[0] + 12), 0x8) = (M(f32, a0, 0x10) + -1e+03f);
    *(f32 *)(v10[0] + 24) = (M(f32, a0, 0x8) + -1e+03f);
    M(f32, (v10[0] + 24), 0x4) = 0.05f;
    M(f32, (v10[0] + 24), 0x8) = (M(f32, a0, 0x10) + 1e+03f);
    *(f32 *)(v10[0] + 36) = (M(f32, a0, 0x8) + 1e+03f);
    M(f32, (v10[0] + 36), 0x4) = 0.05f;
    M(f32, (v10[0] + 36), 0x8) = (M(f32, a0, 0x10) + 1e+03f);
    njDrawTriangle3D(((u8 *)v10), 2, 0x80000062);
    v80[1] = v80[2] = v80[3] = 1.0f;
    v80[0] = (M(f32, a0, 0x18) * 0.25f);
    njSetConstantMaterial(((u8 *)v80));
    v78 = (a1 + 112);
    v7C = D_018147C0;
    v74 = 0;
    v60[3] = 1.0f;
    v70 = 1.0f;
    M(f32, a0, 0xc) = (M(f32, a0, 0xc) + ((M(f32, a1, 0x2c) - 5e+01f) / 6.0f));
    (*(s32 (**)(s32, s32, s32))UtilWorldToScreenSlot)(0, (a0 + 8), ((u8 *)v60));
    M(f32, a0, 0xc) = (M(f32, a0, 0xc) - ((M(f32, a1, 0x2c) - 5e+01f) / 6.0f));
    *(s32 *)&v60[2] = 0;
    (*(s32 (**)(s32, s32, f32, s32))BtlDrawSprite2DAspectSlot)(((u8 *)v60), 1, -3.2f, 50);
    v80[0] = v80[1] = v80[2] = v80[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v80));
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
    if (M(f32, a0, 0x24) < 1.0f) {
        vB0[1] = vB0[2] = vB0[3] = 1.0f;
        vB0[0] = ((1.0f - M(f32, a0, 0x24)) * 0.5f);
        njSetConstantMaterial(((u8 *)vB0));
        vA8 = (a1 + 112);
        vAC = D_018147C0;
        vA4 = 0;
        v90[3] = (((M(f32, a1, 0x2c) - 5e+01f) / 3e+01f) * M(f32, a0, 0x24));
        vA0 = (((M(f32, a1, 0x2c) - 5e+01f) / 3e+01f) * M(f32, a0, 0x24));
        v90[1] = (((f32)(*(s16 *)D_018147C6)) * vA0);
        v8 = 0;
        while (v8 < 16) {
            v90[0] = (M(f32, a0, 0x8) + (njSin(((v8 * 0x1000) - (M(s32, a0, 0x1c)))) * M(f32, a0, 0x20)));
            v90[2] = (M(f32, a0, 0x10) + (njCos(((v8 * 0x1000) - (M(s32, a0, 0x1c)))) * M(f32, a0, 0x20)));
            njDrawSprite3D(((u8 *)v90), 0, 50);
            v90[0] = (M(f32, a0, 0x8) + ((M(f32, a0, 0x20) * 0.5f) * njSin((((v8 * 0x1000) - (M(s32, a0, 0x1c))) + 0x800))));
            v90[2] = (M(f32, a0, 0x10) + ((M(f32, a0, 0x20) * 0.5f) * njCos((((v8 * 0x1000) - (M(s32, a0, 0x1c))) + 0x800))));
            njDrawSprite3D(((u8 *)v90), 0, 50);
            v8 = (v8 + 1);
        }
        vB0[0] = vB0[1] = vB0[2] = vB0[3] = 1.0f;
        njSetConstantMaterial(((u8 *)vB0));
    }
    Point3ColTexFree(((u8 *)v10));
}
