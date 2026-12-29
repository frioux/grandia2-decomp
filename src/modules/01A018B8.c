#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;


void func_01A018B8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 52);
    *(f32 *)v8 = 1.0f;
    M(s32, v8, 0x4) = 0;
    M(s32, v8, 0x8) = 0;
    M(f32, v8, 0xc) = 2.5e+02f;
    M(f32, v8, 0x10) = 4e+02f;
    M(f32, v8, 0x14) = 1.0f;
    M(s32, v8, 0x18) = 0;
    M(f32, v8, 0x1c) = 1.0f;
    M(s32, v8, 0x20) = EnvLightAlloc(0x50000);
    *(Block12 *)((u8 *)&v10) = *(Block12 *)(UnitPartPosition(*(s32 *)a0, 30));
    v10 = (v10 + (njSin(M(s32, a0, 0xa8)) * 2e+02f));
    v18 = (v18 + (njCos(M(s32, a0, 0xa8)) * 2e+02f));
    EnvLightSetPosition(M(s32, v8, 0x20), v10, v14, v18);
    EnvLightSetColor(M(s32, v8, 0x20), 1.0f, 0.5f, 1.0f, 3.0f);
    EnvLightSetRange(M(s32, v8, 0x20), 1e+03f, 2e+03f);
    EnvShadowSetLightSlot(M(s32, v8, 0x20));
    M(s32, v8, 0x24) = 0;
}
