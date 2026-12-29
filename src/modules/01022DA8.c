#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod102CameraShot2(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!M(s32, a1, 0x8)) {
        v8 = UnitPartPosition(M(s32, M(s32, a1, 0xc), 0x58), 1);
        vC = ((s32)((((double)(atan2f((*(f32 *)v8 - M(f32, M(s32, a1, 0xc), 0x80)), (M(f32, v8, 0x8) - M(f32, M(s32, a1, 0xc), 0x88))))) * 65536.0) / 6.283184));
        M(f32, a0, 0x58) = 5e+02f;
        M(f32, a0, 0x34) = *(f32 *)v8;
        M(f32, a0, 0x38) = (M(f32, v8, 0x4) + 5e+01f);
        M(f32, a0, 0x3c) = M(f32, v8, 0x8);
        M(s32, a0, 0x4c) = 0x4200;
        M(s32, a0, 0x50) = ((vC + 0x7000) & 0xffff);
        M(s32, a0, 0x54) = -0x600;
        M(s32, a1, 0x8)++;
    }
}
