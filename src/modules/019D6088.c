#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod19DAttack2Draw(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    f32 v20;
    f32 v24;
    f32 v28;
    f32 v2C;
    s32 v30;
    s32 pad34;
    s32 pad38;
    s32 pad3C;
    f32 v40;
    f32 v44;
    f32 v48;
    f32 v4C;
    f32 v50;
    f32 v54;
    f32 v58;
    f32 v5C;
    v4 = M(s32, a0, 0x118);
    if (M(s32, v4, 0x24) > 0) {
        v8 = (v4 + 36);
        njControl3D(0x920);
        njSetConstantAttr(0xffffffff, 0x800);
        v10 = (M(f32, v8, 0x8) - 1.0f);
        v14 = v18 = v1C = 0.0f;
        njSetConstantMaterial(((u8 *)&v10));
        njCnkSetGaMultiAmbient(1.0f, 1.0f, 1.0f);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        M(s32, M(s32, v4, 0x8), 0x18) = M(s32, M(s32, v4, 0xc), 0x18) = M(s32, v8, 0xc);
        M(f32, M(s32, v4, 0x8), 0x20) = M(f32, M(s32, v4, 0xc), 0x20) = M(f32, M(s32, v4, 0x8), 0x28) = M(f32, M(s32, v4, 0xc), 0x28) = M(f32, v8, 0x10);
        njSetTexture(*(s32 *)v4);
        njCnkGaMultiDrawObject(M(s32, v4, 0x8));
        njFogDisable();
        njSetTexture(M(s32, v4, 0x4));
        njCnkGaMultiDrawObject(M(s32, v4, 0xc));
        njFogEnable();
        v20 = v24 = v28 = v2C = 1.0f;
        njSetConstantMaterial(((u8 *)&v20));
        njControl3D(0x100);
    }
    if (M(s32, v4, 0x38) > 0) {
        v8 = (v4 + 68);
        njControl3D(0x920);
        njSetConstantAttr(0xffffffff, 0x800);
        v40 = (M(f32, v4, 0x3c) - 1.0f);
        v44 = v48 = v4C = 0.0f;
        njSetConstantMaterial(((u8 *)&v40));
        njCnkSetGaMultiAmbient(1.0f, 1.0f, 1.0f);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        v30 = 0;
        while (v30 < 6) {
            M(f32, M(s32, v4, 0x10), 0x8) = M(f32, M(s32, v4, 0x14), 0x8) = M(f32, v8, 0x4);
            M(f32, M(s32, v4, 0x10), 0x10) = M(f32, M(s32, v4, 0x14), 0x10) = M(f32, v8, 0x8);
            M(s32, M(s32, v4, 0x10), 0x18) = M(s32, M(s32, v4, 0x14), 0x18) = *(s32 *)v8;
            M(f32, M(s32, v4, 0x10), 0x20) = M(f32, M(s32, v4, 0x14), 0x20) = M(f32, M(s32, v4, 0x10), 0x24) = M(f32, M(s32, v4, 0x14), 0x24) = M(f32, M(s32, v4, 0x10), 0x28) = M(f32, M(s32, v4, 0x14), 0x28) = M(f32, v4, 0x40);
            njSetTexture(*(s32 *)v4);
            njCnkGaMultiDrawObject(M(s32, v4, 0x10));
            njFogDisable();
            njSetTexture(M(s32, v4, 0x4));
            njCnkGaMultiDrawObject(M(s32, v4, 0x14));
            njFogEnable();
            v30 = (v30 + 1);
            v8 = (v8 + 12);
        }
        v50 = v54 = v58 = v5C = 1.0f;
        njSetConstantMaterial(((u8 *)&v50));
        njControl3D(0x100);
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
}
