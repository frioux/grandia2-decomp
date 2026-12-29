#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod19FUnit4Attack1Draw(s32 a0) {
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
    f32 v30;
    f32 v34;
    f32 v38;
    f32 v3C;
    v4 = M(s32, a0, 0x118);
    if (M(s32, v4, 0x60)) {
        DrawViewSet(1);
        njSetTexture(M(s32, v4, 0x20));
        M(f32, M(s32, v4, 0x24), 0x8) = (M(f32, a0, 0x80) + M(f32, a0, 0x98));
        M(f32, M(s32, v4, 0x24), 0xc) = (M(f32, a0, 0x84) + M(f32, a0, 0x9c));
        M(f32, M(s32, v4, 0x24), 0x10) = (M(f32, a0, 0x88) + M(f32, a0, 0xa0));
        M(s32, M(s32, v4, 0x24), 0x14) = M(s32, a0, 0xa4);
        M(s32, M(s32, v4, 0x24), 0x18) = M(s32, a0, 0xa8);
        M(s32, M(s32, v4, 0x24), 0x1c) = M(s32, a0, 0xac);
        njCnkEasyDrawMotion(M(s32, v4, 0x24), M(s32, v4, 0x28), M(f32, a0, 0x38));
    }
    if (M(s32, v4, 0x3c) > 0) {
        v8 = ((M(s32, a0, 0x118)) + 60);
        njSetTexture(M(s32, v4, 0x20));
        if (M(f32, v8, 0x4) < 1.0f) {
            njFogDisable();
            njCnkSetEasyLightColor(1.0f, 1.0f, 1.0f);
            njCnkSetEasyLightIntensity(0.0f, (1.0f - M(f32, v8, 0x4)));
            njCnkSetEasyLight(0.0f, 1.0f, 0.0f);
            njCnkEasyDrawMotion(M(s32, v4, 0x2c), M(s32, v4, 0x30), M(f32, v4, 0x54));
            njFogEnable();
        }
        DrawViewSet(1);
        njControl3D(0x920);
        njSetConstantAttr(0xffffffff, 0x800);
        if (0.0f < M(f32, v8, 0x4)) {
            v10 = (M(f32, v8, 0x4) - 0.0f);
            v14 = v18 = v1C = 0.0f;
            njSetConstantMaterial(((u8 *)&v10));
            njCnkEasyDrawMotion(M(s32, v4, 0x34), M(s32, v4, 0x38), M(f32, v4, 0x54));
        }
        if (0.0f < M(f32, v8, 0x1c)) {
            njCnkSetGaMultiAmbient(1.0f, 1.0f, 1.0f);
            njCnkSetGaMultiLightNum(0);
            njCnkSetGaMultiLightMatrices();
            v20 = (M(f32, v8, 0x1c) - 1.0f);
            v24 = v28 = v2C = 0.0f;
            njSetConstantMaterial(((u8 *)&v20));
            M(f32, M(s32, v4, 0xc), 0x20) = M(f32, M(s32, v4, 0xc), 0x24) = M(f32, M(s32, v4, 0xc), 0x28) = M(f32, M(s32, v4, 0x14), 0x20) = M(f32, M(s32, v4, 0x14), 0x24) = M(f32, M(s32, v4, 0x14), 0x28) = M(f32, M(s32, v4, 0x1c), 0x20) = M(f32, M(s32, v4, 0x1c), 0x24) = M(f32, M(s32, v4, 0x1c), 0x28) = M(f32, v8, 0x20);
            njSetTexture(M(s32, v4, 0x8));
            njCnkGaMultiDrawObject(M(s32, v4, 0xc));
            njSetTexture(M(s32, v4, 0x10));
            njCnkGaMultiDrawObject(M(s32, v4, 0x14));
            njSetTexture(M(s32, v4, 0x18));
            njCnkGaMultiDrawObject(M(s32, v4, 0x1c));
        }
        v30 = v34 = v38 = v3C = 1.0f;
        njSetConstantMaterial(((u8 *)&v30));
        njControl3D(0x100);
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    DrawViewSet(0);
}
