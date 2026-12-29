#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 D_0104604C[];
extern s32 BtlMod103CameraShot7();

void BtlMod103Move78MovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = *(s32 *)D_0104604C;
    v14 = M(s32, v10, 0x118);
    if (a1 == 5) {
        M(s32, v10, 0x50)++;
        M(s32, v10, 0x54) = 0;
    } else if (a1 == 38) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 70) {
        movSetBlendMode(a0, 1);
        BtlUnitsSetSpeed(0, 7, 0.0f);
        CameraStart(0, 0, (((M(s32, v10, 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), BtlMod103CameraShot7);
    } else if (a1 == 220) {
        IpPanelSetMode(4, 16, 1);
        IpGaugeSetShown(1);
    }
    switch (a1) {
    case 16:
        SePlayHeld(0x92c, 0);
        break;
    case 46:
        SePlayHeld(0x92d, 0);
        break;
    case 76:
        SePlayHeld(0x92e, 0);
        break;
    case 106:
        SePlayHeld(0x92f, 0);
        break;
    case 136:
        SePlayHeld(0x930, 0);
        break;
    case 166:
        SePlayHeld(0x931, 0);
        break;
    case 196:
        SePlayHeld(0x932, 0);
        break;
    case 226:
        SePlayHeld(0x933, 0);
        break;
    }
}
