#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_014908F8(s32 a0) {
    njReleaseTexture((a0 + 0x1e4));
    njReleaseTexture((a0 + 92));
    njReleaseTexture(M(s32, a0, 0x44));
    BattleFree(M(s32, a0, 0x44));
    BattleFree(M(s32, a0, 0x40));
    BattleFree(M(s32, a0, 0x48));
    BattleFree(M(s32, a0, 0x4c));
}
