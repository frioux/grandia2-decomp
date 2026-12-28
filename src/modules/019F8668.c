#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_019F8668(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x118);
    njReleaseTexture(M(s32, v4, 0x8));
    njReleaseTexture(M(s32, v4, 0x10));
    njReleaseTexture(M(s32, v4, 0x18));
    njReleaseTexture(M(s32, v4, 0x20));
    BattleFree(M(s32, v4, 0x8));
    BattleFree(M(s32, v4, 0xc));
    BattleFree(M(s32, v4, 0x10));
    BattleFree(M(s32, v4, 0x14));
    BattleFree(M(s32, v4, 0x18));
    BattleFree(M(s32, v4, 0x1c));
    BattleFree(M(s32, v4, 0x20));
    BattleFree(M(s32, v4, 0x24));
    BattleFree(M(s32, v4, 0x28));
    BattleFree(M(s32, v4, 0x2c));
    BattleFree(M(s32, v4, 0x30));
    BattleFree(M(s32, v4, 0x34));
    BattleFree(M(s32, v4, 0x38));
    BattleFree(*(s32 *)v4);
    BattleFree(M(s32, v4, 0x4));
    BattleFree(M(s32, a0, 0x118));
}
