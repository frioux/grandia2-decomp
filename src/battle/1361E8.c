#include "common.h"
#include "slots.h"

extern void IpGaugeUpdate();
extern void IpPanelFrameUpdate();
extern void BtlHudDmgUpdate();
extern s32 BtlRadarDraw();
extern s32 IpTurnBarDraw();
extern s32 IpStatusPanelsDraw();
extern s32 BtlHudDmgDraw();
extern s32 btlHudHideFlags;

void BtlHudUpdate(void) {
    IpPanelFrameUpdate();
    IpGaugeUpdate();
    BtlHudDmgUpdate();
}

void BtlHudDraw(void) {
    s32 temp_v1;
    s32 var_v0;
    int new_var;
    s32 var_v0_2;
    s32 var_v0_3;
    temp_v1 = btlHudHideFlags;
    if (!(temp_v1 & 0x1000)) {
        new_var = 4;
        var_v0 = temp_v1 & new_var;
        if (temp_v1 & 1) {
            BtlRadarDraw();
            ;
        }
        var_v0_2 = btlHudHideFlags & 2;
        if ((btlHudHideFlags & 4) != 0) {
            IpStatusPanelsDraw();
            ;
        }
        if ((btlHudHideFlags & 2) != 0) {
            IpTurnBarDraw();
            var_v0_3 = btlHudHideFlags & 8;
        }
        var_v0_3 = btlHudHideFlags & 8;
        if (var_v0_3 != 0) {
            BtlHudDmgDraw();
        }
    }
}

extern s32 btlDebugPadPressed;
extern s32 btlDebugCursor;
extern u8 D_001682F0[];
extern u8 D_00168300[];
extern u8 D_00168308[];
extern u8 D_00168310[];
extern u8 D_00168318[];
extern void DbgBtlPrintCursor(s32, s32);
extern void DbgBtlPrintOnOff(s32, s32, s32);

#define mPrint (*(void (**)(s32, u8 *))njPrintSlot)

/* Debug menu page that switches the radar, damage and information displays. */
void DebugDisplayPage(void) {
    if (btlDebugPadPressed & 0x10) {
        if (--btlDebugCursor < 0) {
            btlDebugCursor = 3;
        }
    } else if (btlDebugPadPressed & 0x20) {
        if (++btlDebugCursor >= 4) {
            btlDebugCursor = 0;
        }
    } else if (btlDebugPadPressed & 0xC0) {
        btlHudHideFlags ^= 1 << btlDebugCursor;
    }
    mPrint(0x10007, D_001682F0);
    DbgBtlPrintCursor(2, btlDebugCursor + 9);
    mPrint(0x40009, D_00168300);
    mPrint(0x4000A, D_00168308);
    mPrint(0x4000B, D_00168310);
    mPrint(0x4000C, D_00168318);
    DbgBtlPrintOnOff(0xB, 9, btlHudHideFlags & 1);
    DbgBtlPrintOnOff(0xB, 0xA, btlHudHideFlags & 2);
    DbgBtlPrintOnOff(0xB, 0xB, btlHudHideFlags & 4);
    DbgBtlPrintOnOff(0xB, 0xC, btlHudHideFlags & 8);
}
