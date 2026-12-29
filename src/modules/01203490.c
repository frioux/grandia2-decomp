#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod120Move1Draw(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    v4 = M(s32, a0, 0x118);
    njFogDisable();
    njControl3D(0x820);
    njSetConstantAttr(0xffffffff, 0x1800);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    v10 = v14 = v18 = v1C = 0.0f;
    njCnkSetEasyMultiAmbient(1.0f, 1.0f, 1.0f);
    njCnkSetEasyMultiLight(0);
    njCnkSetEasyMultiLightMatrices();
    if (0.0f < M(f32, v4, 0x28)) {
        v10 = (M(f32, v4, 0x28) - 1.0f);
        njSetConstantMaterial(((u8 *)&v10));
        njSetTexture(M(s32, v4, 0xc));
        njCnkEasyMultiDrawObject(M(s32, v4, 0x8));
    }
    if (0.0f < M(f32, v4, 0x2c)) {
        v10 = (M(f32, v4, 0x2c) - 1.0f);
        njSetConstantMaterial(((u8 *)&v10));
        njSetTexture(M(s32, v4, 0x14));
        njCnkEasyMultiDrawObject(M(s32, v4, 0x10));
    }
    if (0.0f < M(f32, v4, 0x30)) {
        v10 = (M(f32, v4, 0x30) - 1.0f);
        njSetConstantMaterial(((u8 *)&v10));
        njSetTexture(M(s32, v4, 0x1c));
        njCnkEasyMultiDrawObject(M(s32, v4, 0x18));
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    v10 = v14 = v18 = v1C = 1.0f;
    njSetConstantMaterial(((u8 *)&v10));
    njControl3D(0x100);
    DrawViewSet(0);
    njFogEnable();
}
