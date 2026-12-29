#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod107CameraShot3(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 1e+03f;
        M(s32, a0, 0x38) = 0;
        M(s32, a1, 0x8)++;
    }
}
