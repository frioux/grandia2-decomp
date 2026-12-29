#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01052A08(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x118);
    njReleaseTexture((v4 + 24));
    njReleaseTexture(M(s32, v4, 0x8));
    BattleFree(M(s32, v4, 0x8));
    BattleFree(M(s32, v4, 0xc));
    BattleFree(M(s32, v4, 0x10));
    BattleFree(M(s32, v4, 0x14));
    BattleFree(*(s32 *)v4);
    BattleFree(M(s32, v4, 0x4));
    BattleFree(M(s32, a0, 0x118));
}
