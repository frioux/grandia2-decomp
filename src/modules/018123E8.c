#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_018123E8(s32 a0) {
    njReleaseTexture((a0 + 112));
    njReleaseTexture(M(s32, a0, 0xac));
    njReleaseTexture((a0 + 196));
    BattleFree(M(s32, a0, 0xac));
    *(s32 *)(M(s32, M(s32, a0, 0xa8), 0x4)) = M(s32, a0, 0xb4);
    BattleFree(M(s32, a0, 0xb0));
    BattleFree(M(s32, a0, 0xa8));
}
