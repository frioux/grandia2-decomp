#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_0193CA90(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 204);
    *(s32 *)v8 = 1;
    M(s32, v8, 0x4) = 0;
    M(s32, v8, 0x8) = 0;
    M(s32, v8, 0x1c) = 1;
    M(s32, v8, 0xc) = EnvLightAlloc(0x30000);
    EnvLightSetColor(M(s32, v8, 0xc), 1.0f, 0.5f, 0.5f, 1.5f);
    EnvLightSetRange(M(s32, v8, 0xc), 2e+02f, 8e+02f);
    EnvShadowSetLightSlot(M(s32, v8, 0xc));
}
