#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01230818(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x118);
    njReleaseTexture(M(s32, v4, 0x304));
    njReleaseTexture((v4 + 216));
    njReleaseTexture((v4 + 0x260));
    njReleaseTexture((v4 + 0x2f8));
    BattleFree(M(s32, v4, 0x300));
    BattleFree(M(s32, v4, 0x304));
    BattleFree(*(s32 *)v4);
    BattleFree(M(s32, v4, 0x4));
    BattleFree(M(s32, a0, 0x118));
}
