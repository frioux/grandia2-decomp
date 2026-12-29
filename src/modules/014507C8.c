#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_014507C8(s32 a0) {
    njReleaseTexture(M(s32, a0, 0x8));
    njReleaseTexture(M(s32, a0, 0x10));
    njReleaseTexture((a0 + 224));
    njReleaseTexture((a0 + 0x1a8));
    njReleaseTexture((a0 + 0x240));
    BattleFree(M(s32, a0, 0x8));
    BattleFree(M(s32, a0, 0x4));
    BattleFree(M(s32, a0, 0x10));
    BattleFree(M(s32, a0, 0xc));
}
