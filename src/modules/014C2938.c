#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlCameraShotPtr[];
extern f32 func_014C2370(s32);
extern f32 func_014C24B8(s32);
extern s32 func_014C26D8(s32, s32);
extern f32 func_014C2808(s32);

void func_014C2938(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10[4];
    f32 v20[4];
    f32 v30;
    f32 v34;
    s32 pad38;
    s32 pad3C;
    f32 v40[4];
    s32 v50;
    f32 v54;
    f32 v58;
    v4 = M(s32, a0, 0x14);
    vC = (v4 + 0x1d8);
    v8 = (v4 + 88);
    while (((u32)v8 < vC)) {
        if (M(s32, v8, 0x4)) {
            *(Block12 *)((u8 *)v20) = M(Block12, *(s32 *)v8, 128);
            v20[1] = M(f32, UnitPartPosition(*(s32 *)(*(s32 *)v8), 1), 0x4);
            v10[0] = (v20[0] - M(f32, *(s32 *)btlCameraShotPtr, 0x20));
            v10[1] = (v20[1] - M(f32, *(s32 *)btlCameraShotPtr, 0x24));
            v10[2] = (v20[2] - M(f32, *(s32 *)btlCameraShotPtr, 0x28));
            njUnitVector(((u8 *)v10));
            v30 = func_014C2370(M(s32, v8, 0x8));
            if (0.0f < v30) {
                v34 = func_014C24B8(M(s32, v8, 0x8));
                v30 = (v30 * 0.5f);
                v30 = (v30 / v34);
                njControl3D(0);
                M(f32, M(s32, v4, 0x8), 0x8) = v20[0];
                M(f32, M(s32, v4, 0x8), 0xc) = v20[1];
                M(f32, M(s32, v4, 0x8), 0x10) = v20[2];
                M(f32, M(s32, v4, 0x8), 0x20) = M(f32, M(s32, v4, 0x8), 0x28) = (v34 * M(f32, v4, 0x50));
                M(f32, M(s32, v4, 0x8), 0x24) = (v34 * 0.9f);
                func_014C26D8(v4, v8);
                njCnkSetEasyMultiLight(2);
                njCnkSetEasyMultiLightSwitch(1, 1);
                njCnkSetEasyMultiLightColor(1, v30, v30, v30);
                func_002578D0(1, v10[0], v10[1], v10[2]);
                njCnkSetEasyMultiLightSwitch(2, 1);
                njCnkSetEasyMultiLightColor(2, v30, v30, v30);
                func_002578D0(2, (-v10[0]), (-v10[1]), (-v10[2]));
                njCnkSetEasyMultiAmbient(0.5f, 0.5f, 0.5f);
                njColorBlendingMode(0, 8);
                njColorBlendingMode(1, 10);
                njCnkSetEasyMultiLightMatrices();
                njSetTexture(M(s32, v4, 0xc));
                njCnkEasyMultiDrawObject(M(s32, v4, 0x8));
            }
            v30 = func_014C2808(M(s32, v8, 0x8));
            if (0.0f < v30) {
                M(f32, M(s32, v4, 0x10), 0x8) = v20[0];
                M(f32, M(s32, v4, 0x10), 0xc) = v20[1];
                M(f32, M(s32, v4, 0x10), 0x10) = v20[2];
                M(f32, M(s32, v4, 0x10), 0x20) = M(f32, M(s32, v4, 0x10), 0x24) = M(f32, M(s32, v4, 0x10), 0x28) = 1.0f;
                njControl3D(0x800);
                njSetConstantAttr(0xffffefff, 0x800);
                njColorBlendingMode(0, 11);
                njColorBlendingMode(1, 9);
                v30 = (v30 * -1.0f);
                njCnkSetSimpleMultiLight(2);
                njCnkSetSimpleMultiLightSwitch(1, 1);
                njCnkSetSimpleMultiLightColor(1, v30, v30, v30);
                func_00257B88(1, v10[0], v10[1], v10[2]);
                njCnkSetSimpleMultiLightSwitch(2, 1);
                njCnkSetSimpleMultiLightColor(2, v30, v30, v30);
                func_00257B88(2, (-v10[0]), (-v10[1]), (-v10[2]));
                njCnkSetSimpleMultiAmbient(1.0f, 1.0f, 1.0f);
                njCnkSetSimpleMultiLightMatrices();
                njSetTexture(M(s32, v4, 0x14));
                njCnkSimpleMultiDrawObject(M(s32, v4, 0x10));
                M(f32, M(s32, v4, 0x18), 0x8) = v20[0];
                M(f32, M(s32, v4, 0x18), 0xc) = v20[1];
                M(f32, M(s32, v4, 0x18), 0x10) = v20[2];
                M(f32, M(s32, v4, 0x18), 0x20) = M(f32, M(s32, v4, 0x18), 0x24) = M(f32, M(s32, v4, 0x18), 0x28) = 1.0f;
                v30 = (v30 * -1.0f);
                njControl3D(0x810);
                njSetConstantAttr(0xffffefff, 0x800);
                v40[0] = v40[1] = v40[2] = v40[3] = v30;
                njSetConstantMaterial(((u8 *)v40));
                njColorBlendingMode(0, 8);
                njColorBlendingMode(1, 10);
                njCnkSimpleMultiDrawObject(M(s32, v4, 0x18));
            }
        }
        v8 = (v8 + 32);
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
    njControl3D(0x100);
    njSetTexture((v4 + 40));
    njSetTextureNum(0);
    v8 = (v4 + 0x868);
    vC = (v4 + 0x1d8);
    while (((u32)vC < v8)) {
        if (M(s32, vC, 0x78)) {
            v34 = M(f32, M(s32, vC, 0x70), 0x80);
            v30 = M(f32, M(s32, vC, 0x70), 0x88);
            v54 = (njSin(M(s32, vC, 0x74)) * M(f32, vC, 0x88));
            v58 = (njCos(M(s32, vC, 0x74)) * M(f32, vC, 0x88));
            v50 = vC;
            *(f32 *)v50 = (v34 + ((-v58) + v54));
            M(f32, v50, 0x8) = (v30 + ((-v54) - v58));
            M(s32, v50, 0x14) = M(s32, vC, 0x80);
            M(s32, v50, 0x18) = M(s32, vC, 0x84);
            v50 = (v50 + 28);
            *(f32 *)v50 = (v34 + ((-v58) - v54));
            M(f32, v50, 0x8) = (v30 + ((-v54) + v58));
            M(s32, v50, 0x14) = M(s32, vC, 0x80);
            M(s32, v50, 0x18) = M(s32, vC, 0x84);
            v50 = (v50 + 28);
            *(f32 *)v50 = (v34 + (v58 + v54));
            M(f32, v50, 0x8) = (v30 + (v54 - v58));
            M(s32, v50, 0x14) = M(s32, vC, 0x80);
            M(s32, v50, 0x18) = M(s32, vC, 0x84);
            v50 = (v50 + 28);
            *(f32 *)v50 = (v34 + (v58 - v54));
            M(f32, v50, 0x8) = (v30 + (v54 + v58));
            M(s32, v50, 0x14) = M(s32, vC, 0x80);
            M(s32, v50, 0x18) = M(s32, vC, 0x84);
            njDrawTexture3DH(vC, 4, 1);
        }
        vC = (vC + 140);
    }
    v40[0] = v40[1] = v40[2] = v40[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v40));
    DrawViewSet(0);
}
