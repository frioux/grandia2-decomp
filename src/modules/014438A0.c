#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 gSpecialBattlePtr[];

void BtlMod144CameraShot2(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!M(s32, a1, 0x8)) {
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
        vC = ((M(s32, a1, 0xc)) + 128);
        M(f32, a0, 0x58) = ((njSqrt((((*(f32 *)v8 - *(f32 *)vC) * (*(f32 *)v8 - *(f32 *)vC)) + ((M(f32, v8, 0x8) - M(f32, vC, 0x8)) * (M(f32, v8, 0x8) - M(f32, vC, 0x8))))) * 0.5f) + 224.0f);
        M(f32, a0, 0x34) = ((*(f32 *)v8 + *(f32 *)vC) * 0.5f);
        M(f32, a0, 0x38) = 1e+02f;
        M(f32, a0, 0x3c) = ((M(f32, v8, 0x8) + M(f32, vC, 0x8)) * 0.5f);
        M(s32, a0, 0x4c) = 0x3800;
        M(s32, a0, 0x50) = (((s32)((((double)(atan2f((*(f32 *)v8 - *(f32 *)vC), (M(f32, v8, 0x8) - M(f32, vC, 0x8))))) * 65536.0) / 6.283184)) + 0x1000);
        if (((*(s32 *)(*(s32 *)gSpecialBattlePtr) == 6) && (*(s32 *)(M(s32, a1, 0xc)) == 5))) {
            M(f32, a0, 0x58) = (M(f32, a0, 0x58) + 1e+02f);
            M(s32, a0, 0x50) = (((M(s32, a0, 0x50)) + 0x8000) & 0xffff);
        }
        M(s32, a0, 0x54) = -0x400;
        M(s32, a1, 0x8)++;
    }
}
