#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod125Move1Draw(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    s32 v20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    f32 v30;
    f32 v34;
    f32 v38;
    f32 v3C;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 64);
    njFogDisable();
    if (0.0f < M(f32, v8, 0x8)) {
        njControl3D(0x820);
        njSetConstantAttr(0xffffffff, 0x1800);
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        v10 = v14 = v18 = v1C = (M(f32, v8, 0x8) - 1.0f);
        njSetConstantMaterial(((u8 *)&v10));
        njSetTexture(M(s32, v4, 0xc));
        v20 = UnitPartPosition(*(s32 *)a0, 57);
        M(f32, M(s32, v4, 0x8), 0x8) = *(f32 *)v20;
        M(f32, M(s32, v4, 0x8), 0xc) = (M(f32, v20, 0x4) + -201.0f);
        M(f32, M(s32, v4, 0x8), 0x10) = M(f32, v20, 0x8);
        M(s32, M(s32, v4, 0x8), 0x18) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
        njCnkSetEasyMultiAmbient(1.0f, 1.0f, 1.0f);
        njCnkSetEasyMultiLight(0);
        njCnkSetEasyMultiLightMatrices();
        njCnkEasyMultiDrawObject(M(s32, v4, 0x8));
    }
    v30 = v34 = v38 = v3C = 1.0f;
    njSetConstantMaterial(((u8 *)&v30));
    njControl3D(0x100);
    DrawViewSet(0);
    njFogEnable();
}
