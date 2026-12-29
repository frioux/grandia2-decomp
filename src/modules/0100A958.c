#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod100CameraShot15(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!M(s32, a1, 0x8)) {
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
        vC = (((s32)((((double)(atan2f((-(*(f32 *)v8)), (-(M(f32, v8, 0x8)))))) * 65536.0) / 6.283184)) - 0x4000);
        *(s32 *)a1 = ((*(s32 *)a1) | 0x2000);
        M(f32, a0, 0x40) = (*(f32 *)v8 - (njSin((vC + 0x2800)) * 5e+02f));
        M(f32, a0, 0x44) = 5e+01f;
        M(f32, a0, 0x48) = (M(f32, v8, 0x8) - (njCos((vC + 0x2800)) * 5e+02f));
        M(s32, a0, 0x54) = 0x800;
        M(s32, a1, 0x8)++;
    }
    vC = UnitPartPosition(*(s32 *)(M(s32, a1, 0xc)), 1);
    M(f32, a0, 0x34) = *(f32 *)vC;
    M(f32, a0, 0x38) = M(f32, vC, 0x4);
    M(f32, a0, 0x3c) = M(f32, vC, 0x8);
}
