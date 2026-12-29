#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlCameraShotPtr[];
extern u8 btlMoviePlayerPtr[];
extern s32 BtlMod15ACameraShot2();
extern s32 BtlMod15ACameraShot3();

void FxMod15AMovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = a0;
    v14 = M(s32, v10, 0x14);
    switch (M(s32, v14, 0x20)) {
    case 0:
        break;
    case 1:
        if (a1 >= 144) {
            M(s32, v14, 0x20)++;
        }
        break;
    case 2:
        if (a1 >= 208) {
            M(s32, v14, 0x20)++;
            movSetVisible(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            M(s32, v10, 0x8)++;
            M(s32, v10, 0xc) = 0;
            BtlUnitsSetSpeed(M(s32, v10, 0x18), 2, 1.0f);
            M(s32, *(s32 *)btlCameraShotPtr, 0x10) = v10;
            CameraStart(0, 0, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, v10, 0x18), 0x58)]), BtlMod15ACameraShot2);
        }
        break;
    case 3:
        break;
    case 4:
        if (a1 >= 253) {
            M(s32, v14, 0x20)++;
            M(s32, v10, 0x8)++;
            M(s32, v10, 0xc) = 0;
            M(s32, v14, 0xb8) = 0;
            M(s32, v14, 0xb4)++;
            M(s32, *(s32 *)btlCameraShotPtr, 0x10) = v10;
            CameraStart(0, 0, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, v10, 0x18), 0x58)]), BtlMod15ACameraShot3);
            BtlUnitsSetSpeed(M(s32, v10, 0x18), 2, 1.0f);
            BtlUnitHitAreaTargets(M(s32, v10, 0x18), 0);
            BtlFadeStart(1, 0xffffffff, 0xffffff, 156);
            IpPanelSetMode(4, 16, 1);
            IpGaugeSetShown(1);
        }
        break;
    }
    switch (a1) {
    case 22:
        SePlayHeld(0x60a, 0);
        break;
    case 37:
        SePlayHeld(0x60b, 0);
        break;
    case 75:
        SePlayHeld(0x60c, 0);
        break;
    case 90:
        SePlayHeld(0x60d, 0);
        break;
    case 144:
        SePlayHeld(0x60e, 0);
        break;
    case 217:
        SePlayHeld(0x60f, 0);
        SePlayHeld(0x610, 0);
        break;
    }
}
