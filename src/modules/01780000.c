#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01780468();

s32 func_01780000(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = BattleAlloc(0x210);
    v4 = M(s32, a0, 0x14);
    return func_01780468;
}
