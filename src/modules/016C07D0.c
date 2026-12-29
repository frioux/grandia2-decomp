#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_016C07D0(s32 a0, s32 a1) {
    njReleaseTexture((a1 + 44));
    njReleaseTexture((a1 + 24));
    BattleFree(M(s32, a1, 0x8));
    BattleFree(a1);
}
