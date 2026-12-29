#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_014007B8(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x118);
    njReleaseTexture((v4 + 204));
    njReleaseTexture(M(s32, v4, 0xd8));
    BattleFree(M(s32, v4, 0xd8));
    BattleFree(M(s32, v4, 0xd4));
    BattleFree(*(s32 *)v4);
    BattleFree(M(s32, v4, 0x4));
    BattleFree(M(s32, a0, 0x118));
}
