#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01800228(s32 a0) {
    njReleaseTexture(M(s32, a0, 0xc));
    BattleFree(M(s32, a0, 0xc));
    BattleFree(M(s32, a0, 0x8));
}
