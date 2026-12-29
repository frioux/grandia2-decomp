#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01908808(s32 a0) {
    s32 v4;
    v4 = ((M(s32, a0, 0x118)) + 48);
    *(s32 *)v4 = 1;
    M(s32, v4, 0x4) = 0;
    M(s32, v4, 0x8) = EnvLightAlloc(0x10000);
    EnvLightSetPosition(M(s32, v4, 0x8), (M(f32, a0, 0x80) + (njSin(M(s32, a0, 0xa8)) * 3e+02f)), 6e+02f, (M(f32, a0, 0x88) + (njCos(M(s32, a0, 0xa8)) * 3e+02f)));
    EnvLightSetColor(M(s32, v4, 0x8), 1.0f, 0.5f, 0.5f, 1.5f);
    EnvLightSetRange(M(s32, v4, 0x8), 1e+03f, 2e+03f);
    SePlay(0x12f, 0);
}
