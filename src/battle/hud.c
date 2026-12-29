/* The HUD drawn over the fight: what runs each frame, and its debug page. */
#include "common.h"
#include "btl_hud.h"
#include "slots.h"
#include "btl_actor.h"

#define mPrint (*(void (**)(s32, u8 *))njPrintSlot)

extern void IpGaugeUpdate();
extern void IpPanelFrameUpdate();
extern void BtlHudDmgUpdate();
extern s32 BtlRadarDraw();
extern s32 IpTurnBarDraw();
extern s32 IpStatusPanelsDraw();
extern s32 BtlHudDmgDraw();
extern s32 btlDebugPadPressed;
extern s32 btlDebugCursor;
extern u8 dbgDisplayPageTitleText[];
extern u8 dbgDisplayPageLine1Text[];
extern u8 dbgDisplayPageLine2Text[];
extern u8 dbgDisplayPageLine3Text[];
extern u8 dbgDisplayPageLine4Text[];
extern void DbgBtlPrintCursor(s32, s32);
extern void DbgBtlPrintOnOff(s32, s32, s32);

void BtlHudUpdate(void) {
    IpPanelFrameUpdate();
    IpGaugeUpdate();
    BtlHudDmgUpdate();
}

void BtlHudDraw(void) {
    if (!(btlHudHideFlags & HUD_OFF)) {
        if (btlHudHideFlags & HUD_RADAR) {
            BtlRadarDraw();
        }
        if (btlHudHideFlags & HUD_STATUS_PANELS) {
            IpStatusPanelsDraw();
        }
        if (btlHudHideFlags & HUD_TURN_BAR) {
            IpTurnBarDraw();
        }
        if (btlHudHideFlags & HUD_DAMAGE) {
            BtlHudDmgDraw();
        }
    }
}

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
    mPrint(0x10007, dbgDisplayPageTitleText);
    DbgBtlPrintCursor(2, btlDebugCursor + 9);
    mPrint(0x40009, dbgDisplayPageLine1Text);
    mPrint(0x4000A, dbgDisplayPageLine2Text);
    mPrint(0x4000B, dbgDisplayPageLine3Text);
    mPrint(0x4000C, dbgDisplayPageLine4Text);
    DbgBtlPrintOnOff(0xB, 9, btlHudHideFlags & 1);
    DbgBtlPrintOnOff(0xB, 0xA, btlHudHideFlags & 2);
    DbgBtlPrintOnOff(0xB, 0xB, btlHudHideFlags & 4);
    DbgBtlPrintOnOff(0xB, 0xC, btlHudHideFlags & 8);
}
