#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01441A70(s32 a0) {
    njReleaseTexture(M(s32, a0, 0x2fc));
    njReleaseTexture((a0 + 208));
    njReleaseTexture((a0 + 0x258));
    njReleaseTexture((a0 + 0x2f0));
    BattleFree(M(s32, a0, 0x2f8));
    BattleFree(M(s32, a0, 0x2fc));
}
