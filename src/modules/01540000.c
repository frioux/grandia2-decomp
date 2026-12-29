#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod154Update();

s32 FxMod154Entry(s32 a0) {
    M(s32, a0, 0x14) = BattleAlloc(248);
    return FxMod154Update;
}
