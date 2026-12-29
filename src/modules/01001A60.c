#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01001A60(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x118);
    njReleaseTexture((v4 + 224));
    njReleaseTexture(M(s32, v4, 0x11c));
    BattleFree(M(s32, v4, 0x118));
    BattleFree(M(s32, v4, 0x120));
    BattleFree(M(s32, v4, 0x124));
    BattleFree(M(s32, v4, 0x128));
    BattleFree(*(s32 *)v4);
    BattleFree(M(s32, v4, 0x4));
    BattleFree(M(s32, v4, 0x8));
    BattleFree(M(s32, a0, 0x118));
}
