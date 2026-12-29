#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_016B0F90();

s32 func_016B0000(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = BattleAlloc(0x1150);
    v4 = M(s32, a0, 0x14);
    return func_016B0F90;
}
