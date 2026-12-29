#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlMoviePlayerPtr[];
extern u8 D_01029904[];

void BtlMod102Move70MovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    s32 v18;
    v10 = *(s32 *)D_01029904;
    v14 = M(s32, v10, 0x118);
    v18 = M(s32, v10, 0x120);
    if (a1 == 45) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 90) {
        movSetVisible(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
        CameraStart(4, 0, v10, 0);
        BtlUnitsSetSpeed(v10, 1, 1.0f);
        M(s32, v10, 0x54)++;
    } else if (a1 == 143) {
        movSetBlendMode(a0, 1);
        CameraStart(7, 0, 0, 0);
    } else if (a1 == 190) {
        IpPanelSetMode(4, 16, 1);
        IpGaugeSetShown(1);
    }
    switch (a1) {
    case 2:
        SePlayHeld(0x217, 0);
        break;
    case 22:
        SePlayHeld(0x8c2, 0);
        break;
    case 38:
        SePlayHeld(0x218, 0);
        break;
    case 76:
        SePlayHeld(0x8be, 0);
        break;
    case 78:
        SePlayHeld(0x8c3, 0);
        break;
    case 91:
        SePlayHeld(0x8bf, 0);
        break;
    case 128:
        SePlayHeld(0x8c0, 0);
        break;
    case 166:
        SePlayHeld(0x8c1, 0);
        break;
    }
}
