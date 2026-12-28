#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01244658(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x118);
    njReleaseTexture((v4 + 0x13c));
    njReleaseTexture((v4 + 20));
    BattleFree(M(s32, v4, 0x4));
    BattleFree(*(s32 *)v4);
    BattleFree(M(s32, a0, 0x118));
}
