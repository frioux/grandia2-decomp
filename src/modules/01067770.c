#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod106CameraShot9(s32 a0, s32 a1) {
    s32 v8;
    if (!M(s32, a1, 0x8)) {
        *(s32 *)a1 = ((*(s32 *)a1) | 0x2000);
        M(s32, a0, 0x78) = (((M(s32, M(s32, a1, 0xc), 0xa8)) - 0x5c00) & 0xffff);
        M(s32, a0, 0x54) = 0x500;
        M(s32, a1, 0x8)++;
    }
    v8 = UnitPartPosition(*(s32 *)(M(s32, a1, 0xc)), 1);
    M(f32, a0, 0x34) = (*(f32 *)v8 + (njSin(M(s32, M(s32, a1, 0xc), 0xa8)) * 2e+02f));
    M(f32, a0, 0x38) = M(f32, v8, 0x4);
    M(f32, a0, 0x3c) = (M(f32, v8, 0x8) + (njCos(M(s32, M(s32, a1, 0xc), 0xa8)) * 2e+02f));
    M(f32, a0, 0x40) = (M(f32, a0, 0x34) - (njSin(M(s32, a0, 0x78)) * 1e+03f));
    M(f32, a0, 0x44) = (M(f32, v8, 0x4) + 8e+01f);
    M(f32, a0, 0x48) = (M(f32, a0, 0x3c) - (njCos(M(s32, a0, 0x78)) * 1e+03f));
}
