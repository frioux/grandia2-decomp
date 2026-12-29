#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod170Update();

s32 FxMod170Entry(s32 a0) {
    M(s32, a0, 0x14) = BattleAlloc(0xf37c);
    return FxMod170Update;
}
