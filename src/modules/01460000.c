#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod146Update();

s32 FxMod146Entry(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = BattleAlloc(48);
    v4 = M(s32, a0, 0x14);
    M(s32, v4, 0x14) = 0;
    M(s32, v4, 0x18) = (((s32)((((f32)(syRand())) / 32768.0f) * 16384.0f)) + 0x6000);
    M(s32, v4, 0x1c) = -0x80000000;
    M(s32, v4, 0x20) = 0;
    M(f32, v4, 0x24) = 0.029411765f;
    M(s32, v4, 0x28) = 0;
    M(f32, v4, 0x2c) = 0.055555556f;
    return FxMod146Update;
}
