#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_0193CE58(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 236);
    *(f32 *)v8 = 1.0f;
    M(s32, v8, 0x4) = 0;
    M(s32, v8, 0x8) = 0;
    M(s32, v8, 0xc) = EnvLightAlloc(0x30000);
    EnvLightSetPosition(M(s32, v8, 0xc), 0.0f, 25.0f, 0.0f);
    EnvLightSetColor(M(s32, v8, 0xc), 1.0f, 0.5f, 0.5f, 1.5f);
    EnvLightSetRange(M(s32, v8, 0xc), 2e+02f, 1e+03f);
    M(f32, M(s32, v4, 0x40), 0x8) = M(f32, M(s32, v4, 0x40), 0x10) = 0.0f;
    M(f32, M(s32, v4, 0x40), 0xc) = 0.1f;
    M(s32, M(s32, v4, 0x40), 0x14) = M(s32, M(s32, v4, 0x40), 0x18) = M(s32, M(s32, v4, 0x40), 0x1c) = 0;
    EnvShadowSetLightSlot(M(s32, v8, 0xc));
}
