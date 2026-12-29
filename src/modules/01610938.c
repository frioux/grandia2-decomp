#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01610938(s32 a0) {
    njReleaseTexture((a0 + 92));
    BattleFree(M(s32, a0, 0x34));
    BattleFree(M(s32, a0, 0x30));
    BattleFree(M(s32, a0, 0x2c));
    BattleFree(M(s32, a0, 0x28));
    BattleFree(a0);
}
