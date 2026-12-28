#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_015815E0(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x14);
    njReleaseTexture((v4 + 0x354));
    njReleaseTexture((v4 + 0x10c));
    njReleaseTexture((v4 + 248));
    njReleaseTexture((v4 + 228));
    BattleFree(M(s32, v4, 0xd4));
    BattleFree(M(s32, v4, 0xd0));
    BattleFree(M(s32, v4, 0xcc));
    BattleFree(M(s32, a0, 0x14));
}
