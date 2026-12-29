#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern f32 func_01622398(s32);
extern f32 func_016227D8(s32, s32);
extern f32 func_01622AC8(s32, s32);
extern f32 func_01622BA8(s32, s32);
extern f32 func_01622DB8(s32, s32);
extern f32 func_01622F38(s32, s32);

void func_01620A88(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    s32 v1C;
    s32 v20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    f32 v30[4];
    s16 v40;
    s16 v42;
    s16 v44;
    s16 v46;
    s16 v48;
    s16 v4A;
    s16 v4C;
    s16 v4E;
    s16 v50;
    s16 v52;
    s32 pad54;
    s32 pad58;
    s32 pad5C;
    f32 v60[4];
    f32 v70[1];
    s32 v74;
    s32 v78;
    s32 v7C;
    f32 v80[4];
    v4 = M(s32, a0, 0x14);
    v8 = (v4 + 52);
    njFogDisable();
    v10 = M(f32, M(s32, v4, 0x114), 0x80);
    v14 = M(f32, M(s32, v4, 0x114), 0x88);
    v18 = func_016227D8(v8, M(s32, a0, 0xc));
    njControl3D(0);
    v1C = (((s32)(v18 * 255.0f)) * 0x1010101);
    v20 = 0;
    M(s32, v4, 0x150) = M(s32, v4, 0x16c) = M(s32, v4, 0x188) = M(s32, v4, 0x1a4) = v1C;
    M(s32, v4, 0x154) = M(s32, v4, 0x170) = M(s32, v4, 0x18c) = M(s32, v4, 0x1a8) = v20;
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njSetTexture((v4 + 44));
    njSetTextureNum(0);
    njDrawTexture3DH((v4 + 0x13c), 4, 1);
    v18 = func_01622AC8(v8, M(s32, a0, 0xc));
    v14 = func_01622BA8(v8, M(s32, a0, 0xc));
    if (!(!(0.0f < v18) || !(0.0f < v14))) {
        M(f32, M(s32, v4, 0x4), 0x8) = M(f32, M(s32, v4, 0x114), 0x80);
        switch (M(s32, v8, 0x1c)) {
        case 0:
            M(f32, M(s32, v4, 0x4), 0xc) = (M(f32, v8, 0x20) + M(f32, UnitPartPosition(*(s32 *)(M(s32, v4, 0x114)), 1), 0x4));
            break;
        case 1:
        default:
            M(f32, M(s32, v4, 0x4), 0xc) = M(f32, v8, 0x20);
            break;
        }
        M(f32, M(s32, v4, 0x4), 0x10) = M(f32, M(s32, v4, 0x114), 0x88);
        M(f32, M(s32, v4, 0x4), 0x20) = M(f32, M(s32, v4, 0x4), 0x24) = M(f32, M(s32, v4, 0x4), 0x28) = v18;
        v20 = M(s32, M(s32, v4, 0x4), 0x2c);
        M(s32, v20, 0x18) = M(s32, v4, 0x1b0);
        v20 = M(s32, v20, 0x30);
        M(s32, v20, 0x18) = M(s32, v4, 0x1b4);
        njControl3D(0x8800);
        njSetConstantAttr(0xffffffff, 0x1900);
        v30[0] = (v14 - 1.0f);
        v30[1] = v30[2] = v30[3] = 0.0f;
        njSetConstantMaterial(((u8 *)v30));
        njSetCnkBlendMode(0x2100);
        njCnkSetGaMultiAmbient(0.5f, 0.5f, 0.5f);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njSetTexture((v4 + 24));
        njCnkGaMultiDrawObject(M(s32, v4, 0x4));
    }
    v18 = func_01622DB8(v8, M(s32, a0, 0xc));
    v14 = func_01622F38(v8, M(s32, a0, 0xc));
    if (!(!(0.0f < v18) || !(0.0f < v14))) {
        M(f32, M(s32, v4, 0x8), 0x8) = M(f32, M(s32, v4, 0x114), 0x80);
        M(s32, M(s32, v4, 0x8), 0xc) = 0;
        M(f32, M(s32, v4, 0x8), 0x10) = M(f32, M(s32, v4, 0x114), 0x88);
        M(f32, M(s32, v4, 0x8), 0x20) = 1.0f;
        M(f32, M(s32, v4, 0x8), 0x24) = v18;
        M(f32, M(s32, v4, 0x8), 0x28) = 1.0f;
        njControl3D(0x8800);
        njSetConstantAttr(0xffffffff, 0x1900);
        v30[0] = (v14 - 1.0f);
        v30[1] = v30[2] = v30[3] = 0.0f;
        njSetConstantMaterial(((u8 *)v30));
        njSetCnkBlendMode(0x2100);
        njCnkSetGaMultiAmbient(0.5f, 0.5f, 0.5f);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njSetTexture((v4 + 24));
        njCnkGaMultiDrawObject(M(s32, v4, 0x8));
    }
    v30[0] = v30[1] = v30[2] = v30[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v30));
    v4A = 0;
    v48 = 0;
    v4E = 255;
    v4C = 255;
    v50 = 0;
    v52 = 0;
    v78 = (v4 + 44);
    v7C = ((u8 *)&v40);
    v74 = 0;
    v1C = (v4 + 0xcbc);
    v20 = (v4 + 0x1bc);
    while ((u32)v20 < v1C) {
        if (*(s32 *)v20 >= 0) {
            v40 = v42 = M(f32, v20, 0x10);
            v44 = v46 = (v40 >> 1);
            v60[3] = v70[0] = func_01622398(v20);
            *(Block12 *)((u8 *)v60) = M(Block12, v20, 20);
            njDrawSprite3D(((u8 *)v60), 0, 50);
        }
        v20 = (v20 + 44);
    }
    v80[0] = v80[1] = v80[2] = v80[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v80));
    njControl3D(0x100);
    DrawViewSet(0);
    njFogEnable();
}
