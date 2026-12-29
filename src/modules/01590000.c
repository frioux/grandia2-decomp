#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod159Update();

s32 FxMod159Entry(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = BattleAlloc(32);
    v4 = M(s32, a0, 0x14);
    *(s32 *)v4 = 0;
    M(s32, v4, 0x4) = 0;
    M(s32, v4, 0x8) = 0;
    M(s32, v4, 0xc) = 0;
    M(s32, v4, 0x10) = 0;
    M(f32, v4, 0x14) = M(f32, v4, 0x18) = M(f32, v4, 0x1c) = 0.0f;
    return FxMod159Update;
}
