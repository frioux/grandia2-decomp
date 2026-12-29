#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_0193CFD0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 236);
    if (*(f32 *)v8 <= 0.0f) return;
    *(f32 *)v8 = (*(f32 *)v8 - 0.020833334f);
    M(f32, v8, 0x4) = ((njSin(((M(s32, v8, 0x8)) * 0x155)) * 2.0f) + 0.5f);
    M(s32, v8, 0x8)++;
    if (*(f32 *)v8 <= 0.0f) {
        EnvLightFree(M(s32, v8, 0xc));
        EnvShadowSetLightBlend(0.0f);
        vC = 0;
        while (vC < 4) {
            M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), 0x8) = ((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), 0x8)) & (-5));
            vC = (vC + 1);
        }
    } else {
        EnvLightSetIntensity(M(s32, v8, 0xc), (*(f32 *)v8 * (((((f32)(syRand())) / 32768.0f) * 0.2f) + 0.8f)));
        EnvShadowSetLightBlend(*(f32 *)v8);
    }
}
