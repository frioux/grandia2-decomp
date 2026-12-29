#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod103CameraShot10(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x60) = -4.0f;
        M(s32, a0, 0x74) = 0;
        M(s32, a1, 0x8)++;
    }
    M(f32, a0, 0x60) = (M(f32, a0, 0x60) + 0.4f);
    M(f32, a0, 0x38) = (M(f32, a0, 0x38) + M(f32, a0, 0x60));
    if ((((M(s32, a0, 0x4c)) & 0xffff) < 0x7e00)) {
        if (M(s32, a0, 0x74) < 128) {
            M(s32, a0, 0x74) = ((M(s32, a0, 0x74)) + 4);
        }
        M(s32, a0, 0x4c) = ((M(s32, a0, 0x4c)) + (M(s32, a0, 0x74)));
    }
}
