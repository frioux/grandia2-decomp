#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01452460(s32 a0) {
    s32 v4;
    v4 = (a0 + 0x480);
    njCnkSetEasyMultiLight(1);
    njCnkSetEasyMultiLightSwitch(1, 1);
    njCnkSetEasyMultiAmbient(0.0f, 0.0f, 0.0f);
    njCnkSetEasyMultiLightColor(1, (*(f32 *)v4 * 0.33f), (*(f32 *)v4 * 0.33f), (*(f32 *)v4 * 0.33f));
    njCnkSetEasyMultiLightVector(0.0f, -1.0f, 0.0f);
    njCnkSetEasyMultiLightMatrices();
    njSetTexture(M(s32, a0, 0x10));
    M(f32, M(s32, a0, 0xc), 0x20) = M(f32, M(s32, a0, 0xc), 0x24) = M(f32, M(s32, a0, 0xc), 0x28) = (M(f32, v4, 0x4) * 3.0f);
    njCnkEasyMultiDrawObject(M(s32, a0, 0xc));
}
