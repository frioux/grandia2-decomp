#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;


void func_01230938(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    M(s32, a1, 0x308) = 0;
    M(s32, a1, 0x310) = M(s32, a0, 0x58);
    M(Block12, a1, 0x318) = *(Block12 *)(UnitPartPosition(*(s32 *)a0, 6));
    M(Block12, a1, 0x324) = *(Block12 *)(UnitPartPosition(M(s32, a0, 0x58), 1));
    M(f32, a1, 0x324) = (M(f32, a1, 0x324) - M(f32, a1, 0x318));
    M(f32, a1, 0x328) = (M(f32, a1, 0x328) - M(f32, a1, 0x31c));
    M(f32, a1, 0x32c) = (M(f32, a1, 0x32c) - M(f32, a1, 0x320));
    M(f32, a1, 0x314) = (*(f32 (**)(s32))njUnitVectorSlot)((a1 + 0x324));
    M(s32, a1, 0x330) = EnvLightAlloc(0x30000);
    M(f32, a1, 0x334) = 1.0f;
    EnvLightSetPosition(M(s32, a1, 0x330), M(f32, a1, 0x318), M(f32, a1, 0x31c), M(f32, a1, 0x320));
    EnvLightSetColor(M(s32, a1, 0x330), 1.0f, 5.0f, 2.0f, 0.8f);
    EnvShadowSetLightSlot(M(s32, a1, 0x330));
    EnvShadowSetLightBlend(0.9f);
    EnvLightBlendDirection(0.0f, -1.0f, 0.0f, 1.0f);
    v8 = (a1 + 0x33c);
    vC = (a1 + 0x133c);
    while (((u32)v8 < vC)) {
        *(s16 *)v8 = 0;
        M(s16, v8, 0x2) = 0;
        M(s32, v8, 0x4) = 0;
        v8 = (v8 + 32);
    }
}
