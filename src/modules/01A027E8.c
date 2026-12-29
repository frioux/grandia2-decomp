#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod19FCameraShot14(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 1.1e+03f;
        M(f32, a0, 0x34) = (M(f32, M(s32, a1, 0xc), 0x80) + (njSin(M(s32, M(s32, a1, 0xc), 0xa8)) * 1.2e+03f));
        M(f32, a0, 0x38) = 3e+02f;
        M(f32, a0, 0x3c) = (M(f32, M(s32, a1, 0xc), 0x88) + (njCos(M(s32, M(s32, a1, 0xc), 0xa8)) * 1.2e+03f));
        M(s32, a0, 0x4c) = 0x2d00;
        M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) - 0x7000) & 0xffff);
        M(s32, a0, 0x54) = -0xc00;
        M(s32, a1, 0x8)++;
    }
}
