#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod197Attack0Draw(s32 a0) {
    s32 v4;
    s32 v8;
    f32 vC;
    v4 = M(s32, a0, 0x118);
    if (M(s32, v4, 0x10) > 0) {
        v8 = (v4 + 16);
        njFogDisable();
        njSetTexture(M(s32, v4, 0x8));
        M(f32, M(s32, v4, 0xc), 0x8) = (M(f32, a0, 0x80) + (njSin(M(s32, a0, 0xa8)) * 3e+02f));
        M(f32, M(s32, v4, 0xc), 0xc) = -2.1e+02f;
        M(f32, M(s32, v4, 0xc), 0x10) = (M(f32, a0, 0x88) + (njCos(M(s32, a0, 0xa8)) * 3e+02f));
        M(s32, M(s32, v4, 0xc), 0x18) = M(s32, a0, 0xa8);
        vC = (M(f32, v8, 0x4) * 0.5f);
        njCnkSetGaMultiAmbient(vC, vC, vC);
        njCnkSetGaMultiLightNum(0);
        njCnkSetGaMultiLightMatrices();
        njCnkGaMultiDrawObject(M(s32, v4, 0xc));
        njFogEnable();
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
    }
}
