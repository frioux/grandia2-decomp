#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod190CameraShot4(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!M(s32, a1, 0x8)) {
        v8 = ((*(s32 *)btlUnitsPtr) + ((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254));
        M(f32, a0, 0x58) = 7e+02f;
        M(s32, a0, 0x4c) = 0x3200;
        M(s32, a0, 0x50) = ((((s32)((((double)(atan2f((M(f32, v8, 0x80) - M(f32, M(s32, a1, 0xc), 0x80)), (M(f32, v8, 0x88) - M(f32, M(s32, a1, 0xc), 0x88))))) * 65536.0) / 6.283184)) + 0x9e00) & 0xffff);
        M(s32, a0, 0x54) = 0x200;
        M(f32, a0, 0x38) = 1.5e+02f;
        M(s32, a1, 0x8) = ((M(s32, M(s32, a1, 0xc), 0x58)) + 0x100);
    }
    v8 = ((M(s32, a1, 0xc)) + 128);
    vC = (((((M(s32, a1, 0x8)) & 15) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
    M(f32, a0, 0x34) = ((*(f32 *)vC + *(f32 *)v8) * 0.5f);
    M(f32, a0, 0x3c) = ((M(f32, vC, 0x8) + M(f32, v8, 0x8)) * 0.5f);
}
