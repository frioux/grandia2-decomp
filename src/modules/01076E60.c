#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod107Move93Draw(s32 a0) {
    s32 v4;
    s32 v8;
    f32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x118);
    njFogDisable();
    if (0.0f < M(f32, v4, 0x18)) {
        v8 = (v4 + 24);
        njSetTexture(M(s32, v4, 0xc));
        M(f32, M(s32, v4, 0x10), 0x8) = M(f32, v8, 0x8);
        M(f32, M(s32, v4, 0x10), 0xc) = M(f32, v8, 0xc);
        M(f32, M(s32, v4, 0x10), 0x10) = M(f32, v8, 0x10);
        M(f32, M(s32, v4, 0x10), 0x20) = M(f32, M(s32, v4, 0x10), 0x24) = M(f32, M(s32, v4, 0x10), 0x28) = (M(f32, v8, 0x4) * 0.3f);
        ModelTreeScrollUv(M(s32, v4, 0x10), 0, ((s16)(((f32)(M(s32, v8, 0x14))) * 8.0f)));
        vC = (*(f32 *)v8 * 0.5f);
        njCnkSetGaMultiAmbient(vC, vC, vC);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njCnkGaMultiDrawObject(M(s32, v4, 0x10));
        ModelTreeScrollUv(M(s32, v4, 0x10), 0, ((s16)(-(((f32)(M(s32, v8, 0x14))) * 8.0f))));
    }
    njFogEnable();
    DrawViewSet(1);
    v8 = ((M(s32, a0, 0x118)) + 48);
    v10 = 0;
    for (; v10 < 64; v10 = (v10 + 1), v8 = (v8 + 64)) {
        if (*(f32 *)v8 <= 0.0f) continue;
        M(f32, M(s32, v4, 0x14), 0x8) = M(f32, v8, 0x10);
        M(f32, M(s32, v4, 0x14), 0xc) = M(f32, v8, 0x14);
        M(f32, M(s32, v4, 0x14), 0x10) = M(f32, v8, 0x18);
        M(s32, M(s32, v4, 0x14), 0x14) = M(s32, v8, 0x28);
        M(s32, M(s32, v4, 0x14), 0x18) = M(s32, v8, 0x2c);
        M(s32, M(s32, v4, 0x14), 0x1c) = M(s32, v8, 0x30);
        M(f32, M(s32, v4, 0x14), 0x20) = (M(f32, v8, 0x4) * *(f32 *)v8);
        M(f32, M(s32, v4, 0x14), 0x24) = (M(f32, v8, 0x4) * *(f32 *)v8);
        M(f32, M(s32, v4, 0x14), 0x28) = (M(f32, v8, 0x4) * *(f32 *)v8);
        njCnkEasyDrawObject(M(s32, v4, 0x14));
    }
    DrawViewSet(0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
}
