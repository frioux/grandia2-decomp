#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod158Update();

s32 FxMod158Entry(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = BattleAlloc(0x950);
    v4 = M(s32, a0, 0x14);
    UtilFillWords(v4, 0x254, 0);
    return FxMod158Update;
}
