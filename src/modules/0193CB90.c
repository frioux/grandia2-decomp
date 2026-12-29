#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_0193CB90(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    s32 v1C;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 204);
    if (*(s32 *)v8 <= 0) return;
    switch (*(s32 *)v8) {
    case 1:
        M(f32, v8, 0x4) = ((((f32)(M(s32, v8, 0x8))) / 32.0f) * (((((f32)(syRand())) / 32768.0f) * 0.5f) + 0.5f));
        EnvShadowSetLightBlend((((f32)(M(s32, v8, 0x8))) / 32.0f));
        if (M(s32, v8, 0x8) >= 32) {
            (*(s32 *)v8)++;
        }
        break;
    case 2:
        M(f32, v8, 0x4) = (((((f32)(syRand())) / 32768.0f) * 0.5f) + 0.5f);
        break;
    }
    v10 = -0.098f;
    v14 = 0.103f;
    v18 = 100.701f;
    v1C = 55;
    BtlUnitCalcModelPoints(a0, ((u8 *)&v10), 1);
    M(f32, v8, 0x10) = v10;
    M(f32, v8, 0x14) = v14;
    M(f32, v8, 0x18) = v18;
    if (M(s32, v8, 0xc) >= 0) {
        EnvLightSetPosition(M(s32, v8, 0xc), M(f32, v8, 0x10), M(f32, v8, 0x14), M(f32, v8, 0x18));
        EnvLightSetIntensity(M(s32, v8, 0xc), (M(f32, v8, 0x4) * 0.8f));
    }
    M(s32, v8, 0x8)++;
}
