#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod100CameraShot25(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        *(s32 *)a1 = ((*(s32 *)a1) | 0x1000);
        M(s32, a0, 0x4c) = 0x4a00;
        M(s32, a1, 0x8)++;
    }
}
