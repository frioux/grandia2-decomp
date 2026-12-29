#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod169Update();

s32 FxMod169Entry(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = BattleAlloc(0x176c);
    v4 = M(s32, a0, 0x14);
    return FxMod169Update;
}
