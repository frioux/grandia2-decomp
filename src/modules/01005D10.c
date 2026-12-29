#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod100CameraShot6(s32 a0, s32 a1) {
    if (M(s32, a1, 0x8) < 40) {
        M(s32, a1, 0x8)++;
    } else {
        M(f32, a0, 0x38) = (M(f32, a0, 0x38) + 1.0f);
    }
}
