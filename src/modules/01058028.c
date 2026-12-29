#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod105CameraShot6(s32 a0, s32 a1) {
    M(f32, a0, 0x58) = (M(f32, a0, 0x58) + 0.5f);
}
