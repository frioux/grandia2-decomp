#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0106B0A4[];
extern s32 BtlMod106CameraShot11();

void BtlMod106Move88MovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = *(s32 *)D_0106B0A4;
    v14 = M(s32, v10, 0x118);
    if (a1 < 30) {
        if (a1 == 29) {
            CameraStart(0, 0, v10, BtlMod106CameraShot11);
        }
    } else if (a1 < 46) {
        if (a1 == 45) {
            M(f32, v10, 0xc) = 1.0f;
            M(s32, v10, 0x28) = *(s32 *)v14;
            M(s32, v10, 0x2c) = 0;
            M(s32, v10, 0x30) = M(s32, v10, 0x34) = M(s32, v14, 0x4);
            M(f32, v10, 0x38) = M(f32, v10, 0x40) = 0.0f;
            M(f32, v10, 0x44) = (((f32)((u32)(M(s32, M(s32, v10, 0x28), 0x4)))) - 1.0f);
            M(f32, v10, 0x40) = M(f32, v10, 0x44) = BtlMotionKeyTime(v10, 3, 0);
            M(s32, v10, 0x34) = 0;
        } else {
            M(f32, v10, 0xc) = (((f32)(a1 - 30)) / 15.0f);
        }
    } else if (a1 == 109) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 187) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 224) {
        M(s32, v10, 0x54)++;
    }
    switch (a1) {
    case 7:
        SePlayHeld(0x9f6, 0);
        break;
    case 20:
        SePlayHeld(0x37e, 0);
        break;
    case 30:
        SePlayHeld(0x9f7, 0);
        break;
    case 40:
        SePlayHeld(0x37f, 0);
        break;
    case 55:
        SePlayHeld(0x9f8, 0);
        break;
    case 105:
        SePlayHeld(0x9f9, 0);
        SePlayHeld(0x9fa, 0);
        SePlayHeld(0x9fb, 0);
        break;
    }
}
