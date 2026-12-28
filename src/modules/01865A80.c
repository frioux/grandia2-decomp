#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01865A80(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x118);
    njReleaseTexture((v4 + 12));
    BattleFree(M(s32, v4, 0x14));
    BattleFree(M(s32, a0, 0x118));
}
