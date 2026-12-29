#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod114Move1Draw(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x118);
    if (!EnvLightPickNearest(((*(s32 *)v4) + 8), 0)) {
        njCnkEasyDrawObject(*(s32 *)v4);
    } else {
        njCnkEasyMultiDrawObject(*(s32 *)v4);
    }
}
