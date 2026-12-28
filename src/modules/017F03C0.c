#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_017F03C0(s32 a0) {
    njReleaseTexture(M(s32, a0, 0x18));
    njReleaseTexture(M(s32, a0, 0x14));
    BattleFree(M(s32, a0, 0x10));
    BattleFree(M(s32, a0, 0x18));
    BattleFree(M(s32, a0, 0xc));
    BattleFree(M(s32, a0, 0x14));
    BattleFree(M(s32, a0, 0x8));
}
