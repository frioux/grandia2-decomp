#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod10AFree(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x24);
    njReleaseTexture((v4 + 12));
}
