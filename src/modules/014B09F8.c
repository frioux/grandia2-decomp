#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_014B09F8(s32 a0, s32 a1) {
    njReleaseTexture(M(s32, a1, 0x8));
    BattleFree(M(s32, a1, 0x8));
    BattleFree(M(s32, a1, 0x4));
    njReleaseTexture((a1 + 32));
    BattleFree(M(s32, a0, 0x14));
}
