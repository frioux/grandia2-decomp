#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod140CameraShot(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    s32 pad1C;
    s32 v20;
    s32 v24;
    s32 v28;
    f32 v2C;
    if (!M(s32, a1, 0x8)) {
        v20 = M(s32, a1, 0xc);
        v24 = M(s32, v20, 0x118);
        v28 = ((*(s32 *)btlUnitsPtr) + ((M(s32, v24, 0xe4)) * 0x254));
        v10 = (M(f32, v28, 0x80) - M(f32, v20, 0x80));
        v14 = (M(f32, v28, 0x84) - M(f32, v20, 0x84));
        v18 = (M(f32, v28, 0x88) - M(f32, v20, 0x88));
        v2C = (*(f32 (**)(s32))njUnitVectorSlot)(((u8 *)&v10));
        M(f32, a0, 0x58) = 9.6e+02f;
        M(f32, a0, 0x34) = (M(f32, v28, 0x80) - (v10 * 1.5e+02f));
        M(f32, a0, 0x38) = 1e+02f;
        M(f32, a0, 0x3c) = (M(f32, v28, 0x88) - (v18 * 1.5e+02f));
        M(s32, a0, 0x4c) = 0x2400;
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
