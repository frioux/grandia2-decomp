#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_012201E8(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x24);
    njReleaseTexture(M(s32, v4, 0x4));
}
