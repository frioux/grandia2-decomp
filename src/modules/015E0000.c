#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gFxMod15EEffect[];
extern s32 FxMod15EUpdate();

s32 FxMod15EEntry(s32 a0) {
    s32 v4;
    *(s32 *)gFxMod15EEffect = a0;
    M(s32, a0, 0x14) = BattleAlloc(32);
    v4 = M(s32, a0, 0x14);
    return FxMod15EUpdate;
}
