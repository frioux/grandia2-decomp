#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod123CameraShot2(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20;
    s32 v24;
    f32 v28;
    s32 pad2C;
    f32 v30;
    if (!M(s32, a1, 0x8)) {
        v8 = M(s32, a1, 0xc);
        vC = M(s32, v8, 0x118);
        v10 = ((*(s32 *)btlUnitsPtr) + ((M(s32, vC, 0x310)) * 0x254));
        v20 = (M(f32, v10, 0x80) - M(f32, v8, 0x80));
        v24 = 0;
        v28 = (M(f32, v10, 0x88) - M(f32, v8, 0x88));
        v30 = (*(f32 (**)(s32))njUnitVectorSlot)(((u8 *)&v20));
        M(f32, a0, 0x58) = 6.4e+02f;
        M(f32, a0, 0x34) = (M(f32, v10, 0x80) - (v20 * 1.5e+02f));
        M(f32, a0, 0x38) = 1e+02f;
        M(f32, a0, 0x3c) = (M(f32, v10, 0x88) - (v28 * 1.5e+02f));
        M(s32, a0, 0x4c) = 0x3000;
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
