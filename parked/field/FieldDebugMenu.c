/* parked (score 945): every instruction is there; the three callee-saved
 * registers holding the saved pad, the page address and the mode address are
 * assigned in another order (and one temporary differs after the switch). */
#include "common.h"
#include "field_debug.h"

typedef struct {
    u8 pad0[0x44];
    f32 target[3];
    u8 pad50[4];
    s32 unk54;
} Camera;

extern s32 gDebugMode;   /* the menu is showing */
extern s32 gDebugResult; /* the row a list page returns */
extern s32 D_0023646C;   /* the camera's unk54 while the target is shown */
extern u8 D_002397E8;
extern s8 D_002397FF;
extern s8 D_00239800;
extern Camera D_00239DB8;
extern u16 gFieldMap;
extern s32 FieldGetState(void);
extern DebugPad *func_00206718(s32);
extern s32 func_00207758(void);
extern void DebugErrorPage(void);
extern void DebugMem2Page(void);
extern void DebugTestModePage(void);
extern void DebugLightTestPage(void);
extern void DebugCameraPage(void);
extern void DebugPerformancePage(void);
extern void DebugProgramCallPage(void);
extern void DebugMapJumpPage(void);
extern void DebugDispPage(void);
extern void DebugDiscStatusPage(void);
extern void DebugEffectPage(void);
extern void DebugPartyPage(void);
extern void DebugNindowsPage(void);
extern void DebugLightPage(void);
extern void DebugSoundPage(void);
extern void DebugDisplayModePage(void);
extern void DebugObjectPage(void);
extern void DebugHtaPage(void);
extern void DebugMemoryPage(void);
extern void DebugFileModePage(void);
extern void DebugMotionPage(void);
extern void DebugSoMgrPage(void);
extern void DebugWindowPage(void);
extern void DebugPeripheralPage(void);
extern void DebugOccPage(void);
extern void DebugOccsPage(void);
extern void DebugBorderPage(void);
extern void DebugCharacterPage(void);
extern void DebugTexturePage(void);
extern void DebugBgPage(void);
extern void DebugCameraScriptPage(void);
extern void DebugEncountEffectPage(void);
extern void DebugCharacterMovePage(void);
extern void DebugRainPage(void);
extern void DebugFlarePage(void);
extern void DebugParticlePage(void);
extern void DebugIconPage(void);
extern s32 DebugTopMenu(void);
extern s32 DebugMenu1(void);
extern s32 DebugMenu2(void);
extern s32 DebugScenarioPage(void);

/* The debug menu, run by the main loop before the field itself. Pad port 2
 * works the menu: every page reads gFieldPad, which points at it meanwhile. */
void FieldDebugMenu(void) {
    DebugPad *pad;
    s32 area;
    if (FieldGetState() == 0) {
        gFieldPad->held = 0;
        gFieldPad->pressed = 0;
    }
    pad = gFieldPad;
    gFieldPad = func_00206718(0);
    if ((gFieldPad->held & 0x200) && (gFieldPad->pressed & 8)) {
        if (gDebugMode == 1) {
            gDebugMode = 0;
        } else {
            gDebugMode = 1;
            D_002397E8 = 0;
        }
    }
    if ((gDebugMode == 0) && ((gFieldPad->held & 0x404) == 0x404)) {
        if (D_0023646C == 0) {
            D_0023646C = D_00239DB8.unk54;
        }
        D_00239DB8.unk54 = 0x3FED;
        (*((void (**)(s32, const char *, ...)) 0x100810))(0x30004, STR_0023C080, D_00239DB8.target[0]);
        (*((void (**)(s32, const char *, ...)) 0x100810))(0x30005, STR_0023C090, D_00239DB8.target[1]);
        (*((void (**)(s32, const char *, ...)) 0x100810))(0x30006, STR_0023C0A0, D_00239DB8.target[2]);
    } else
        if (D_0023646C != 0) {
        D_00239DB8.unk54 = D_0023646C;
        D_0023646C = 0;
    }
    if ((D_00239800 != 0) && (gDebugMode == 0)) {
        (*((void (**)(s32, const char *)) 0x100818))(0x30003, STR_0023C0B0);
        (*((void (**)(s32, const char *, ...)) 0x100810))(0x30004, STR_0023C0C0, gFieldMap);
        if ((gFieldPad->held & 0x200) || (D_002397FF == 1)) {
            (*((void (**)(s32, const char *)) 0x100818))(0xF0003, STR_0023C0D8);
        }
        area = func_00207758();
        (*((void (**)(s32, const char *, ...)) 0x100810))(0x190003, STR_0023C0E0, area);
    }
    if (gDebugMode != 0) {
        switch (gDebugPage) {
            case 0x0:
                gDebugResult = DebugTopMenu();
                break;
            case 0x100:
                gDebugResult = DebugMenu1();
                break;
            case 0x101:
                DebugCameraPage();
                break;
            case 0x102:
                DebugLightPage();
                break;
            case 0x103:
                DebugPerformancePage();
                break;
            case 0x104:
                DebugProgramCallPage();
                break;
            case 0x105:
                DebugMapJumpPage();
                break;
            case 0x106:
                DebugDispPage();
                break;
            case 0x107:
                DebugPartyPage();
                break;
            case 0x108:
                DebugObjectPage();
                break;
            case 0x109:
                DebugEffectPage();
                break;
            case 0x10A:
                DebugMotionPage();
                break;
            case 0x10B:
                DebugBorderPage();
                break;
            case 0x10C:
                DebugCharacterPage();
                break;
            case 0x10D:
                DebugBgPage();
                break;
            case 0x10E:
                DebugParticlePage();
                break;
            case 0x10F:
                DebugIconPage();
                break;
            case 0x110:
                DebugSoMgrPage();
                break;
            case 0x200:
                gDebugResult = DebugMenu2();
                break;
            case 0x201:
                DebugSoundPage();
                break;
            case 0x202:
                DebugMemoryPage();
                break;
            case 0x203:
                DebugDisplayModePage();
                break;
            case 0x204:
                DebugFileModePage();
                break;
            case 0x205:
                DebugHtaPage();
                break;
            case 0x206:
                DebugDiscStatusPage();
                break;
            case 0x207:
                DebugPeripheralPage();
                break;
            case 0x208:
                DebugOccPage();
                break;
            case 0x209:
                DebugErrorPage();
                break;
            case 0x20A:
                DebugTexturePage();
                break;
            case 0x20B:
                DebugCameraScriptPage();
                break;
            case 0x20C:
                DebugEncountEffectPage();
                break;
            case 0x20D:
                DebugWindowPage();
                break;
            case 0x20E:
                DebugCharacterMovePage();
                break;
            case 0x20F:
                DebugRainPage();
                break;
            case 0x210:
                DebugOccsPage();
                break;
            case 0x211:
                DebugMem2Page();
                break;
            case 0x212:
                DebugFlarePage();
                break;
            case 0x300:
            case 0x301:
                break;
            case 0x400:
                DebugTestModePage();
                break;
            case 0x500:
                DebugLightTestPage();
                break;
            case 0x600:
                DebugNindowsPage();
                break;
            case 0x700:
            case 0x701:
            case 0x702:
            case 0x703:
            case 0x704:
            case 0x705:
            case 0x706:
                gDebugResult = DebugScenarioPage();
                break;
            default:
                gDebugPage = 0;
                break;
        }
        if (gFieldPad->held & 0x200) {
            if (gFieldPad->pressed & 0x20000) {
                s32 category = gDebugPage >> 8;
                s32 item = gDebugPage & 0xFF;
                if ((category == 0) || (item == 0)) {
                    gFieldPad = pad;
                    gDebugPage = 0;
                    return;
                }
                gFieldPad = pad;
                gDebugPage = (category << 8) & 0xFF00;
                return;
            }
            if (gFieldPad->pressed & 0x10000) {
                if (gDebugPage == 0x100) {
                    gDebugPage = gDebugResult + 0x100;
                }
                if (gDebugPage == 0x200) {
                    gDebugPage = gDebugResult + 0x200;
                }
                if (gDebugPage == 0x300) {
                    gDebugPage = 0x301;
                }
                if (gDebugPage == 0x400) {
                    gDebugPage = 0x400;
                }
                if (gDebugPage == 0x500) {
                    gDebugPage = 0x500;
                }
                if (gDebugPage == 0x600) {
                    gDebugPage = 0x600;
                }
                if (gDebugPage == 0x700) {
                    gDebugPage = gDebugResult + 0x700;
                }
                if (gDebugPage == 0) {
                    gDebugPage = gDebugResult << 8;
                }
            }
        }
    }
    do {
        do {
            gFieldPad = pad;
        }
        while (0);
    }
    while (0);
}
