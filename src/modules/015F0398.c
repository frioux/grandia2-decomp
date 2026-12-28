#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_015F0398(s32 a0) {
    BattleFree(*(s32 *)a0);
    BattleFree(M(s32, a0, 0x4));
    BattleFree(M(s32, a0, 0x8));
    BattleFree(M(s32, a0, 0xc));
    BattleFree(M(s32, a0, 0x10));
    BattleFree(M(s32, a0, 0x14));
}
