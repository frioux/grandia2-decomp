/* PARKED at score 7125: which address halves and locals get saved registers differs. */
#include "common.h"
#include "slots.h"

typedef struct  {
    u8 pad0[8];
    u32 held;
    u32 unkC;
    u32 pressed;
} DebugPad;
extern DebugPad *gFieldPad;
extern s32 gDebugPage;

inline static u64 DebugFlagBit(u64 v, s32 n) {
    return (v >> n) & 1;
}
extern s8 gDebugWindowSwitch;
extern u16 gMsgState;
extern s32 gMsgTransition;
extern u32 gMenuRedrawFlags;
extern f32 D_0023796C;
extern u16 gMenuPage;
extern s8 gDebugEnabled;
extern s32 gFieldTexList;
extern u8 gFieldMenuOpen;
extern s8 gMenuRedrawPage;

void MsgPlaySound(s32 sound);
void MsgTick(void);
s32 ScriptVarRead(s32 width, s32 var);
s32 DebugGetMode(void);
void DebugStatusEditInput(void);
void DebugStatusEditPageCheck(void);
void DebugStatusEditDraw(void);
s32 EvtScnrFlagGet(s32 flag);
void SndRestoreEmitters(void);
s32 MenuOpenStep(void);
s32 MenuCloseStep(void);
void MenuSetupScreenLabels(void);
void MenuScreenFade(s32 a);
void MenuItemPageInput(void);
void MenuSkillPageInput(void);
void MenuEquipPageInput(void);
void MenuStatusPageInput(void);
void MenuUpgradePageInput(void);
void MenuSetSkillSetupHelp(void);
void MenuSetSkillPageInput(void);
void MenuTacticsPageInput(void);
void MenuOptionsPageInput(void);
void MenuCardPageUpdate(void);
void MenuCardListInput(void);
void MenuTutorialFilterInput(void);
void MenuSetupPageText(void);
void MenuUpgradeDrawTitle(void);
void MenuTacticsDrawPage(void);
void MenuDrawPage(void);
void MenuDrawPageWindows(void);
void MenuBackgroundDraw();
void MenuDrawTutorialArrows(void);
void DrawSpotlightQuad(s32 *value);
void MenuMemberPanelSetState(s32 a, s32 b, s32 c);
s32 MenuWindowsSetup(void);
void MenuWindowSlide(s32 a, s32 b, s32 c);
s32 MenuWheelUpdate(void);
void MenuApplyPartyChanges(s32 a);
void FldMoveCmdGlobalUpdate(void);
void SaveScreenOpen(s32 a);
void ScreenFadeDrawAll(void);
s32 FogIsOn(void);
void FadeGet(f32 *a, f32 *b);

void MenuUpdate(void) {
    s32 state = gMenuPage;
    s32 held = gFieldPad->held;
    s32 pressed = gFieldPad->pressed;
    f32 time;
    f32 fade;
    u8 open;
    njTextureFilterMode(0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    FldMoveCmdGlobalUpdate();
    ScreenFadeDrawAll();
    FadeGet(&time, &fade);
    if (FogIsOn() != 0) {
        njFogDisable();
    }
    open = gFieldMenuOpen;
    if (open == 1) {
        s32 r = MenuOpenStep();
        if ((fade == 1.0f) && (r == open)) {
            MenuScreenFade(0);
            gFieldMenuOpen = 2;
            gMenuRedrawPage = 0;
        }
        if (FogIsOn() != 0) {
            njFogEnable();
        }
    } else
        if (open == 3) {
        if (fade == 1.0f) {
            if (MenuCloseStep() != 0) {
                njGarbageTexture(gFieldTexList, 0x200);
                MenuScreenFade(0);
                gFieldMenuOpen = 0;
                gMenuPage = 0xFFFF;
                if (EvtScnrFlagGet(0x8DF) == 0) {
                    SndRestoreEmitters();
                }
            }
        } else {
            MenuDrawPageWindows();
            MenuDrawPage();
            MenuBackgroundDraw();
        }
        if (FogIsOn() != 0) {
            njFogEnable();
        }
    } else {
        if (((open != 1) && (gMsgState != 0xFFFF)) && (ScriptVarRead(0, 0x11C) != 0)) {
            MsgTick();
        }
        if (gFieldMenuOpen == 0x63) {
            MenuDrawPageWindows();
            MenuBackgroundDraw();
            MenuSetupScreenLabels();
            MenuSetupPageText();
            gFieldMenuOpen = 2;
            return;
        }
        if (ScriptVarRead(0, 0x11C) != 0) {
            MenuDrawTutorialArrows();
        }
        if (gMsgTransition != 0) {
            DrawSpotlightQuad(&gMsgTransition);
        }
        if (gMenuRedrawPage != 0) {
            gMenuRedrawPage = 0;
            MenuSetupPageText();
            MenuDrawPageWindows();
            MenuBackgroundDraw();
            do {
                if ((gMenuPage & 0xF000) == 0xE000) {
                    MenuDrawPage();
                }
            }
            while (0);
            if (gMenuPage == 0x4000) {
                MenuUpgradeDrawTitle();
            }
            if (gMenuPage == 0x6000) {
                MenuTacticsDrawPage();
            }
        } else
            if (gMenuRedrawFlags & 4) {
            gMenuRedrawFlags &= ~4;
            MenuDrawPageWindows();
            MenuBackgroundDraw();
            if ((gMenuPage & 0xF000) == 0x4000) {
                MenuSetSkillSetupHelp();
            }
        } else {
            if ((DebugGetMode() != 0) && (gDebugWindowSwitch != 0)) {
                DebugStatusEditInput();
                DebugStatusEditDraw();
                DebugStatusEditPageCheck();
                MenuBackgroundDraw();
            } else {
                if ((gMenuPage & 0xF000) != 0xE000) {
                    MenuApplyPartyChanges(0);
                }
                MenuTutorialFilterInput();
                if (fade == 0.0f) {
                    switch (gMenuPage) {
                        case 0xFFFF:
                            MenuWheelUpdate();
                            if ((!(D_0023796C < 160.0f)) && (fade == 0.0f)) {
                            if (gFieldPad->pressed & 4) {
                                gFieldMenuOpen = 0x63;
                                MenuWindowsSetup();
                                switch (gMenuPage & 0xF000) {
                                    case 0x1000:
                                    case 0x2000:
                                    case 0x3000:
                                    case 0x5000:
                                        MenuWindowSlide(0, 2, 1);
                                        break;
                                    case 0x6000:
                                        MenuWindowSlide(0, 2, 1);
                                        break;
                                }
                                MenuDrawPageWindows();
                                MenuBackgroundDraw();
                                goto restore;
                            }
                            if (gFieldPad->pressed & 2) {
                                do {
                                }
                                while (0);
                                MenuMemberPanelSetState(4, 0x12, 1);
                                MenuScreenFade(1);
                                MsgPlaySound(3);
                                gFieldMenuOpen = 3;
                                gFieldPad->held = 0;
                                gFieldPad->pressed = 0;
                            }
                            if (((DebugGetMode() != 0) && (gDebugEnabled != 0)) && ((gFieldPad->held & 0x30000) == 0x30000)) {
                                MenuScreenFade(1);
                                if (gFieldPad->held & 0x200) {
                                    SaveScreenOpen(0);
                                }
                            }
                        }
                            break;
                        case 0:
                        case 0x100:
                        case 0x110:
                        case 0x120:
                        case 0x130:
                            MenuItemPageInput();
                            break;
                        case 0x1000:
                        case 0x1100:
                        case 0x1110:
                        case 0x1120:
                            MenuSkillPageInput();
                            break;
                        case 0x2000:
                        case 0x2100:
                        case 0x2200:
                            MenuEquipPageInput();
                            break;
                        case 0x3000:
                        case 0x3100:
                        case 0x3110:
                            MenuStatusPageInput();
                            break;
                        case 0x4000:
                        case 0x4010:
                        case 0x4100:
                        case 0x4110:
                        case 0x4200:
                        case 0x4210:
                            MenuUpgradePageInput();
                            break;
                        case 0x5000:
                        case 0x5100:
                        case 0x5200:
                            MenuSetSkillPageInput();
                            break;
                        case 0x6000:
                        case 0x6110:
                        case 0x6200:
                            MenuTacticsPageInput();
                            break;
                        case 0x7000:
                            MenuOptionsPageInput();
                            break;
                        case 0xE000:
                        case 0xE001:
                        case 0xE002:
                        case 0xE003:
                        case 0xE010:
                        case 0xE011:
                        case 0xE020:
                            if (fade == 0.0f) {
                            MenuCardPageUpdate();
                        }
                            break;
                        case 0xE800:
                        case 0xE810:
                            if (fade == 0.0f) {
                            MenuCardListInput();
                        }
                            break;
                    }
                }
                if (gMenuPage != state) {
                    MenuDrawPageWindows();
                    MenuBackgroundDraw();
                    gMenuRedrawPage = 1;
                    gMenuRedrawFlags = 0;
                    if ((gMenuPage & 0xF000) == 0xE000) {
                        MenuDrawPage();
                    }
                    MenuApplyPartyChanges(1);
                } else
                    if (gMenuRedrawFlags & 8) {
                    gMenuRedrawFlags = (gMenuRedrawFlags & (~8)) | 4;
                    MenuDrawPageWindows();
                    MenuBackgroundDraw(held);
                } else {
                    MenuDrawPageWindows();
                    MenuDrawPage();
                    MenuBackgroundDraw();
                    if (FogIsOn() != 0) {
                        njFogEnable();
                    }
                }
            }
            restore:
            gFieldPad->held = held;
            gFieldPad->pressed = pressed;
        }
    }
}
