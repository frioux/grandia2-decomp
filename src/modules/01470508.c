#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01470508(s32 a0) {
    BattleFree(M(s32, a0, 0x4));
    BattleFree(*(s32 *)a0);
    BattleFree(a0);
}
