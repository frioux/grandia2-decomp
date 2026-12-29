#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01908470(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 36);
    if (*(s32 *)v8 <= 0) return;
    switch (*(s32 *)v8) {
    case 1:
        M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.05f);
        if (1.0f <= M(f32, v8, 0x4)) {
            M(f32, v8, 0x4) = 1.0f;
            (*(s32 *)v8)++;
        }
        EnvShadowSetLightBlend(M(f32, v8, 0x4));
        break;
    case 2:
        break;
    case 3:
        M(f32, v8, 0x4) = (M(f32, v8, 0x4) - 0.025f);
        if (M(f32, v8, 0x4) <= 0.0f) {
            M(s32, v8, 0x4) = 0;
            *(s32 *)v8 = 0;
            M(s32, a0, 0x104) = 0;
            EnvLightFree(M(s32, v8, 0x8));
            M(s32, v8, 0x8) = -1;
        }
        EnvShadowSetLightBlend(M(f32, v8, 0x4));
        M(f32, M(s32, v4, 0xc), 0x20) = M(f32, M(s32, v4, 0xc), 0x28) = (((1.0f - M(f32, v8, 0x4)) * 0.5f) + 1.0f);
        break;
    }
    ModelTreeScrollUv(M(s32, v4, 0xc), 0, 5);
    vC = UnitPartPosition(*(s32 *)a0, 71);
    M(f32, M(s32, v4, 0xc), 0x8) = (*(f32 *)vC - (njSin(M(s32, a0, 0xa8)) * 2e+02f));
    M(f32, M(s32, v4, 0xc), 0xc) = (M(f32, vC, 0x4) - 1.3e+02f);
    M(f32, M(s32, v4, 0xc), 0x10) = (M(f32, vC, 0x8) - (njCos(M(s32, a0, 0xa8)) * 2e+02f));
    M(s32, M(s32, v4, 0xc), 0x18) = M(s32, a0, 0xa8);
    if (M(s32, v8, 0x8) >= 0) {
        EnvLightSetIntensity(M(s32, v8, 0x8), (M(f32, v8, 0x4) * (((((f32)(syRand())) / 32768.0f) * 0.4f) + 0.6f)));
    }
}
