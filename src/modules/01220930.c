#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01220930(s32 a0) {
    s32 v4;
    v4 = M(s32, M(s32, a0, 0x120), 0x24);
    if (((0.0f < M(f32, a0, 0x108)) && (0.0f < M(f32, a0, 0xc)))) {
        njFogDisable();
        njSetTexture(M(s32, v4, 0x4));
        njCnkSetEasyMultiLight(1);
        njCnkSetEasyMultiLightSwitch(1, 1);
        njCnkSetEasyMultiAmbient(0.0f, 0.0f, 0.0f);
        njCnkSetEasyMultiLightColor(1, (M(f32, a0, 0x108) * M(f32, a0, 0xc)), (M(f32, a0, 0x108) * M(f32, a0, 0xc)), (M(f32, a0, 0x108) * M(f32, a0, 0xc)));
        njCnkSetEasyMultiLightVector((-(njSin(((M(s32, a0, 0xa8)) + 0x4000)))), 0.0f, (-(njCos(((M(s32, a0, 0xa8)) + 0x4000)))));
        njCnkSetEasyMultiLightMatrices();
        M(f32, *(s32 *)v4, 0x8) = M(f32, a0, 0x80);
        M(f32, *(s32 *)v4, 0xc) = M(f32, a0, 0x84);
        M(f32, *(s32 *)v4, 0x10) = M(f32, a0, 0x88);
        M(s32, *(s32 *)v4, 0x18) = M(s32, a0, 0xa8);
        M(f32, *(s32 *)v4, 0x20) = M(f32, *(s32 *)v4, 0x24) = M(f32, *(s32 *)v4, 0x28) = 1.0f;
        njCnkEasyMultiDrawObject(*(s32 *)v4);
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
        njFogEnable();
    }
}
