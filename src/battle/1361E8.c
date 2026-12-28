#include "common.h"
#include "slots.h"

extern void IpGaugeUpdate();
extern void func_001342B8();
extern void BtlHudDmgUpdate();
extern s32 IpPanelDraw();
extern s32 func_00133470();
extern s32 IpGaugeDraw();
extern s32 BtlHudDmgDraw();
extern s32 btlHudHideFlags;

void func_001361E8(void) {
    func_001342B8();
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
            IpPanelDraw();
            ;
        }
        var_v0_2 = btlHudHideFlags & 2;
        if ((btlHudHideFlags & 4) != 0) {
            IpGaugeDraw();
            ;
        }
        if ((btlHudHideFlags & 2) != 0) {
            func_00133470();
            var_v0_3 = btlHudHideFlags & 8;
        }
        var_v0_3 = btlHudHideFlags & 8;
        if (var_v0_3 != 0) {
            BtlHudDmgDraw();
        }
    }
}

extern s32 D_0016184C;
extern s32 btlDebugCursor;
extern u8 D_001682F0[];
extern u8 D_00168300[];
extern u8 D_00168308[];
extern u8 D_00168310[];
extern u8 D_00168318[];
extern void func_0010E350(s32, s32);
extern void func_0010E3A8(s32, s32, s32);

#define mPrint (*(void (**)(s32, u8 *))njPrintSlot)

/* Debug menu page that switches the radar, damage and information displays. */
void DebugDisplayPage(void) {
    if (D_0016184C & 0x10) {
        if (--btlDebugCursor < 0) {
            btlDebugCursor = 3;
        }
    } else if (D_0016184C & 0x20) {
        if (++btlDebugCursor >= 4) {
            btlDebugCursor = 0;
        }
    } else if (D_0016184C & 0xC0) {
        btlHudHideFlags ^= 1 << btlDebugCursor;
    }
    mPrint(0x10007, D_001682F0);
    func_0010E350(2, btlDebugCursor + 9);
    mPrint(0x40009, D_00168300);
    mPrint(0x4000A, D_00168308);
    mPrint(0x4000B, D_00168310);
    mPrint(0x4000C, D_00168318);
    func_0010E3A8(0xB, 9, btlHudHideFlags & 1);
    func_0010E3A8(0xB, 0xA, btlHudHideFlags & 2);
    func_0010E3A8(0xB, 0xB, btlHudHideFlags & 4);
    func_0010E3A8(0xB, 0xC, btlHudHideFlags & 8);
}
