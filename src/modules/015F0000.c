#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod15FUpdate();

s32 FxMod15FEntry(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = BattleAlloc(68);
    v4 = M(s32, a0, 0x14);
    M(s32, v4, 0x1c) = 0;
    return FxMod15FUpdate;
}
