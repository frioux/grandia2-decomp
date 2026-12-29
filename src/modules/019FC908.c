#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod19FCameraShot9(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    if (!M(s32, a1, 0x8)) {
        v8 = ((M(s32, a1, 0xc)) + 128);
        vC = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
        v10 = ((s32)((((double)(atan2f((*(f32 *)v8 - *(f32 *)vC), (M(f32, v8, 0x8) - M(f32, vC, 0x8))))) * 65536.0) / 6.283184));
        *(s32 *)a1 = ((*(s32 *)a1) | 0x2000);
        M(f32, a0, 0x40) = (*(f32 *)v8 + (njSin((v10 - 0x5000)) * 6.5e+02f));
        M(f32, a0, 0x44) = 3e+02f;
        M(f32, a0, 0x48) = (M(f32, v8, 0x8) + (njCos((v10 - 0x5000)) * 6.5e+02f));
        M(s32, a0, 0x54) = -0x600;
        M(s32, a1, 0x8)++;
    }
    v10 = ((M(s32, M(s32, a1, 0xc), 0x118)) + 92);
    if (((*(s32 *)v10 > 0) && (*(s32 *)v10 < 3))) {
        M(f32, a0, 0x34) = M(f32, v10, 0x8);
        M(f32, a0, 0x38) = M(f32, v10, 0xc);
        M(f32, a0, 0x3c) = M(f32, v10, 0x10);
    }
}
