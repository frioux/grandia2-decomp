#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01441330(s32 a0) {
    njCnkSetEasyMultiLight(1);
    njCnkSetEasyMultiLightSwitch(1, 1);
    njCnkSetEasyMultiAmbient(0.0f, 0.0f, 0.0f);
    njCnkSetEasyMultiLightColor(1, M(f32, a0, 0x338), M(f32, a0, 0x338), M(f32, a0, 0x338));
    njCnkSetEasyMultiLightVector(M(f32, a0, 0x344), M(f32, a0, 0x348), M(f32, a0, 0x34c));
    njCnkSetEasyMultiLightMatrices();
    njSetTexture(M(s32, a0, 0x2fc));
    M(f32, M(s32, a0, 0x2f8), 0x20) = M(f32, M(s32, a0, 0x2f8), 0x24) = M(f32, M(s32, a0, 0x2f8), 0x28) = (M(f32, a0, 0x33c) * 0.75f);
    njCnkEasyMultiDrawObject(M(s32, a0, 0x2f8));
}
