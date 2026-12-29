#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod107Move92Draw(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    v4 = M(s32, a0, 0x118);
    if (M(s32, v4, 0xc8) == 3) {
        njCnkEasyDrawObject((v4 + 148));
    }
    njFogDisable();
    if (((M(s32, v4, 0xc8) == 1) || (M(s32, v4, 0xc8) == 2))) {
        njCnkSetEasyLightColor(1.0f, 1.0f, 1.0f);
        njCnkSetEasyLightIntensity(0.0f, 1.0f);
        njCnkSetEasyLight(0.0f, -1.0f, 0.0f);
        if (M(s32, v4, 0xc8) == 1) {
            njSetTexture(M(s32, v4, 0x70));
            M(f32, M(s32, v4, 0x74), 0x8) = (M(f32, a0, 0x80) + M(f32, a0, 0x98));
            M(f32, M(s32, v4, 0x74), 0xc) = (M(f32, a0, 0x84) + M(f32, a0, 0x9c));
            M(f32, M(s32, v4, 0x74), 0x10) = (M(f32, a0, 0x88) + M(f32, a0, 0xa0));
            M(s32, M(s32, v4, 0x74), 0x14) = M(s32, a0, 0xa4);
            M(s32, M(s32, v4, 0x74), 0x18) = M(s32, a0, 0xa8);
            M(s32, M(s32, v4, 0x74), 0x1c) = M(s32, a0, 0xac);
            njCnkEasyDrawMotion(M(s32, v4, 0x74), M(s32, v4, 0x78), M(f32, a0, 0x38));
        }
        if (M(s32, v4, 0xc8) == 2) {
            njSetTexture(M(s32, v4, 0x7c));
            M(f32, M(s32, v4, 0x80), 0x8) = (M(f32, a0, 0x80) + M(f32, a0, 0x98));
            M(f32, M(s32, v4, 0x80), 0xc) = (M(f32, a0, 0x84) + M(f32, a0, 0x9c));
            M(f32, M(s32, v4, 0x80), 0x10) = (M(f32, a0, 0x88) + M(f32, a0, 0xa0));
            M(s32, M(s32, v4, 0x80), 0x14) = M(s32, a0, 0xa4);
            M(s32, M(s32, v4, 0x80), 0x18) = M(s32, a0, 0xa8);
            M(s32, M(s32, v4, 0x80), 0x1c) = M(s32, a0, 0xac);
            njCnkEasyDrawMotion(M(s32, v4, 0x80), M(s32, v4, 0x84), M(f32, a0, 0x38));
        }
        DrawViewSet(0);
    }
    v8 = (v4 + 204);
    njSetTexture(M(s32, v4, 0x8));
    njCnkSetGaMultiAmbient(0.5f, 0.5f, 0.5f);
    njCnkSetGaMultiLightNum(0);
    njCnkSetGaMultiLightMatrices();
    vC = 0;
    for (; vC < 12; vC = (vC + 1), v8 = (v8 + 8)) {
        if (*(s32 *)v8 <= 0) continue;
        njCnkGaMultiDrawObject(((struct { u8 pad[12]; struct { s32 a; } e[1]; } *)v4)->e[vC].a);
    }
    njSetTexture(M(s32, v4, 0x3c));
    v8 = (v4 + 204);
    vC = 0;
    for (; vC < 12; vC = (vC + 1), v8 = (v8 + 8)) {
        if (*(s32 *)v8 <= 0) continue;
        v10 = (M(f32, v8, 0x4) * 0.5f);
        njCnkSetGaMultiAmbient(v10, v10, v10);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njCnkGaMultiDrawObject(((struct { u8 pad[64]; struct { s32 a; } e[1]; } *)v4)->e[vC].a);
    }
    njFogEnable();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
}
