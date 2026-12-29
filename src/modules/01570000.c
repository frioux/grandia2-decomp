#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gFxMod157Effect[];
extern s32 FxMod157Update();

s32 FxMod157Entry(s32 a0) {
    s32 v4;
    *(s32 *)gFxMod157Effect = a0;
    M(s32, a0, 0x14) = BattleAlloc(108);
    v4 = M(s32, a0, 0x14);
    return FxMod157Update;
}
