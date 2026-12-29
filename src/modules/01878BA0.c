#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gFxMod187Sprite[];

void BtlMod187Unit4Attack3Draw(s32 a0) {
    s32 v4;
    s32 v8;
    f32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20;
    f32 v24;
    s32 v28;
    s32 v2C;
    s32 pad30;
    s32 pad34;
    s32 pad38;
    s32 pad3C;
    v4 = M(s32, a0, 0x118);
    njFogDisable();
    if (0.0f < M(f32, v4, 0x1a4)) {
        v8 = (v4 + 0x1a4);
        njSetTexture(M(s32, v4, 0x8));
        M(f32, M(s32, v4, 0xc), 0x8) = M(f32, v8, 0x4);
        M(f32, M(s32, v4, 0xc), 0xc) = M(f32, v8, 0x8);
        M(f32, M(s32, v4, 0xc), 0x10) = M(f32, v8, 0xc);
        vC = (*(f32 *)v8 * 0.5f);
        njCnkSetGaMultiAmbient(vC, vC, vC);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njCnkGaMultiDrawObject(M(s32, v4, 0xc));
    }
    v8 = (v4 + 0x1b8);
    njSetTexture(M(s32, v4, 0x10));
    v10 = 0;
    for (; v10 < 2; v10 = (v10 + 1), v8 = (v8 + 24)) {
        if (*(f32 *)v8 <= 0.0f) continue;
        M(f32, M(s32, v4, 0x14), 0x8) = M(f32, v8, 0x4);
        M(f32, M(s32, v4, 0x14), 0xc) = M(f32, v8, 0x8);
        M(f32, M(s32, v4, 0x14), 0x10) = M(f32, v8, 0xc);
        M(f32, M(s32, v4, 0x14), 0x20) = M(f32, M(s32, v4, 0x14), 0x28) = M(f32, v8, 0x10);
        M(f32, M(s32, v4, 0x14), 0x24) = M(f32, v8, 0x14);
        vC = *(f32 *)v8;
        njCnkSetGaMultiAmbient(vC, vC, vC);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njCnkGaMultiDrawObject(M(s32, v4, 0x14));
    }
    njFogEnable();
    DrawViewSet(1);
    v10 = ((M(s32, a0, 0x118)) + 0x5e8);
    v8 = 0;
    for (; v8 < 64; v8 = (v8 + 1), v10 = (v10 + 64)) {
        if (*(f32 *)v10 <= 0.0f) continue;
        M(f32, M(s32, v4, 0x18), 0x8) = M(f32, v10, 0x10);
        M(f32, M(s32, v4, 0x18), 0xc) = M(f32, v10, 0x14);
        M(f32, M(s32, v4, 0x18), 0x10) = M(f32, v10, 0x18);
        M(s32, M(s32, v4, 0x18), 0x14) = M(s32, v10, 0x28);
        M(s32, M(s32, v4, 0x18), 0x18) = M(s32, v10, 0x2c);
        M(s32, M(s32, v4, 0x18), 0x1c) = M(s32, v10, 0x30);
        M(f32, M(s32, v4, 0x18), 0x20) = (M(f32, v10, 0x4) * *(f32 *)v10);
        M(f32, M(s32, v4, 0x18), 0x24) = (M(f32, v10, 0x4) * *(f32 *)v10);
        M(f32, M(s32, v4, 0x18), 0x28) = (M(f32, v10, 0x4) * *(f32 *)v10);
        njCnkEasyDrawObject(M(s32, v4, 0x18));
    }
    DrawViewSet(0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njSetTexture((v4 + 0x19c));
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0);
    v8 = ((M(s32, a0, 0x118)) + 0x1e8);
    v20 = v24 = 1.0f;
    v28 = 0;
    v2C = 0;
    v10 = 0;
    for (; v10 < 32; v10 = (v10 + 1), v8 = (v8 + 32)) {
        if (*(s32 *)v8 < 0) continue;
        (*(s32 (**)(s32, u32))njSetQuadTextureSlot)(*(s32 *)v8, 0xffffffff);
        BtlSpriteDraw3d(((u8 *)&v20), gFxMod187Sprite, M(f32, v8, 0x8), M(f32, v8, 0xc), M(f32, v8, 0x10), 0.0f);
    }
    njQuadTextureEnd();
}
