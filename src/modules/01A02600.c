#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod19FCameraShot12(s32 a0, s32 a1) {
    s32 v8;
    v8 = UnitPartPosition(*(s32 *)(M(s32, a1, 0xc)), 30);
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 4.8e+02f;
        M(s32, a0, 0x4c) = 0x4600;
        M(s32, a0, 0x54) = 0;
        M(f32, a0, 0x38) = M(f32, v8, 0x4);
        M(s32, a1, 0x8)++;
    }
    M(f32, a0, 0x34) = *(f32 *)v8;
    M(f32, a0, 0x3c) = M(f32, v8, 0x8);
    M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x8000) & 0xffff);
    M(f32, a0, 0x58) = (M(f32, a0, 0x58) + 0.25f);
}
