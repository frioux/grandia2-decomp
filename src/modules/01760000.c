#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod176Update();

s32 FxMod176Entry(s32 a0) {
    M(s32, a0, 0x14) = BattleAlloc(0x448);
    return FxMod176Update;
}
