#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gFxMod14AEffect[];
extern s32 FxMod14AUpdate();

s32 FxMod14AEntry(s32 a0) {
    s32 v4;
    *(s32 *)gFxMod14AEffect = a0;
    M(s32, a0, 0x14) = BattleAlloc(72);
    v4 = M(s32, a0, 0x14);
    return FxMod14AUpdate;
}
