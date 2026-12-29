#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod16BUpdate();

s32 FxMod16BEntry(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = BattleAlloc(0x1150);
    v4 = M(s32, a0, 0x14);
    return FxMod16BUpdate;
}
