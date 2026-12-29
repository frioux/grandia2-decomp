#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_019082E8(s32 a0) {
    s32 v4;
    v4 = ((M(s32, a0, 0x118)) + 36);
    *(s32 *)v4 = 1;
    M(s32, v4, 0x4) = 0;
    M(s32, v4, 0x8) = EnvLightAlloc(0x30000);
    EnvLightSetPosition(M(s32, v4, 0x8), (M(f32, a0, 0x80) + (njSin(M(s32, a0, 0xa8)) * 4e+02f)), 1e+02f, (M(f32, a0, 0x88) + (njCos(M(s32, a0, 0xa8)) * 4e+02f)));
    EnvLightSetColor(M(s32, v4, 0x8), 1.0f, 2.0f, 0.5f, 0.2f);
    EnvLightSetRange(M(s32, v4, 0x8), 8e+02f, 3e+03f);
    EnvShadowSetLightSlot(M(s32, v4, 0x8));
}
