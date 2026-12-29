#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod17BUpdate();

s32 FxMod17BEntry(s32 a0) {
    M(s32, a0, 0x14) = BattleAlloc(16);
    return FxMod17BUpdate;
}
