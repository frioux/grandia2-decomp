#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern s32 func_01663C60(f32);

void func_016626C8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    f32 v10[4];
    s32 v20;
    s32 v24;
    s32 pad28;
    s32 pad2C;
    f32 v30[4];
    f32 v40;
    s32 pad44;
    s32 v48;
    s32 v4C;
    s16 v50;
    s16 v52;
    s16 v54;
    s16 v56;
    s16 v58;
    s16 v5A;
    s16 v5C;
    s16 v5E;
    s16 v60;
    s16 v62;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    njFogDisable();
    if (!(!(0.0f < M(f32, v4, 0x4c)) || !(0.0f < M(f32, v4, 0x50)))) {
        M(f32, M(s32, v4, 0x8), 0x20) = M(f32, v4, 0x50);
        M(f32, M(s32, v4, 0x8), 0x24) = 1.0f;
        M(f32, M(s32, v4, 0x8), 0x28) = M(f32, v4, 0x50);
        njControl3D(0x800);
        njSetConstantAttr(0xffffffff, 0x1900);
        v10[0] = (M(f32, v4, 0x4c) - 1.0f);
        v10[1] = v10[2] = v10[3] = 0.0f;
        njSetConstantMaterial(((u8 *)v10));
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        njCnkSetGaMultiAmbient(0.5f, 0.5f, 0.5f);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njCnkGaMultiDrawObject(M(s32, v4, 0x8));
    }
    v20 = (v4 + 84);
    while (((u32)(v4 + 180) > v20)) {
        if (!(!(0.0f < M(f32, v20, 0x18)) || !(0.0f < M(f32, v20, 0x14)))) {
            M(s32, M(s32, v4, 0x4), 0x18) = ((M(s32, v20, 0x8)) + (M(s32, v20, 0xc)));
            M(f32, M(s32, v4, 0x4), 0x20) = M(f32, v20, 0x14);
            M(f32, M(s32, v4, 0x4), 0x24) = M(f32, v20, 0x10);
            M(f32, M(s32, v4, 0x4), 0x28) = M(f32, v20, 0x14);
            njControl3D(0x800);
            njSetConstantAttr(0xffffffff, 0x1900);
            v10[0] = (M(f32, v20, 0x18) - 1.0f);
            v10[1] = v10[2] = v10[3] = 0.0f;
            njSetConstantMaterial(((u8 *)v10));
            njColorBlendingMode(0, 8);
            njColorBlendingMode(1, 10);
            njCnkSetGaMultiAmbient(0.5f, 0.5f, 0.5f);
            njCnkSetGaMultiLightNum(0);
            njCnkSetGaMultiLightMatrices();
            njCnkGaMultiDrawObject(M(s32, v4, 0x4));
        }
        v20 = (v20 + 48);
    }
    if (0.0f < M(f32, v4, 0xbc)) {
        v24 = ((func_01663C60((M(f32, v4, 0xbc) * 255.0f))) * 0x1010101);
        v20 = (v4 + 192);
        M(s32, v20, 0x14) = v24;
        v20 = (v20 + 24);
        M(s32, v20, 0x14) = v24;
        v20 = (v20 + 24);
        M(s32, v20, 0x14) = v24;
        v20 = (v20 + 24);
        M(s32, v20, 0x14) = v24;
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        njSetTexture((v4 + 48));
        njSetTextureNum(0);
        njDrawTexture3D((v4 + 192), 4, 1);
    }
    if (0.0f < M(f32, v4, 0x128)) {
        v24 = (v4 + 0x12c);
        v20 = (v4 + 0x9c4);
        while (((u32)v24 < v20)) {
            M(f32, M(s32, v24, 0x54), 0x20) = M(f32, v24, 0xc);
            M(f32, M(s32, v24, 0x54), 0x24) = M(f32, v24, 0x4);
            M(f32, M(s32, v24, 0x54), 0x28) = M(f32, v24, 0xc);
            v24 = (v24 + 88);
        }
        njControl3D(0x800);
        njSetConstantAttr(0xffffffff, 0x1900);
        v10[0] = (M(f32, v4, 0x128) - 1.0f);
        v10[1] = v10[2] = v10[3] = 0.0f;
        njSetConstantMaterial(((u8 *)v10));
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        njCnkSetGaMultiAmbient(0.5f, 0.5f, 0.5f);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njSetTexture((v4 + 28));
        njCnkGaMultiDrawObject(M(s32, v4, 0xc));
    }
    if (0.0f < M(f32, v4, 0x9cc)) {
        v10[0] = v10[1] = v10[2] = v10[3] = 1.0f;
        njSetConstantMaterial(((u8 *)v10));
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        v52 = 40;
        v50 = 40;
        v54 = v56 = (v50 >> 1);
        v5A = 0;
        v58 = 0;
        v5E = 255;
        v5C = 255;
        v60 = 0;
        v62 = 0;
        v48 = (v4 + 48);
        v4C = ((u8 *)&v50);
        v24 = (v4 + 0x9d0);
        v20 = (v4 + 0x10d0);
        while (((u32)v24 < v20)) {
            v30[3] = v40 = (M(f32, v4, 0x9cc) * *(f32 *)v24);
            *(Block12 *)((u8 *)v30) = M(Block12, v24, 4);
            njDrawSprite3D(((u8 *)v30), 0, 50);
            v24 = (v24 + 28);
        }
    }
    v10[0] = v10[1] = v10[2] = v10[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v10));
    njControl3D(0x100);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    DrawViewSet(0);
    njFogEnable();
}
