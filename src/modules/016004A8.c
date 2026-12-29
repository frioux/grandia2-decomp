#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_016004A8(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x14);
    njReleaseTexture((v4 + 0x148));
    njReleaseTexture((v4 + 32));
    njReleaseTexture((v4 + 12));
    BattleFree(M(s32, a0, 0x14));
}
