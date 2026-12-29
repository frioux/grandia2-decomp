/*
 * The debug menu: the current mode, the top menu and its two sub menus, the
 * field's own debug menu, and what is drawn over the game while debugging.
 */
#pragma oldas

#include "common.h"
#include "field_debug.h"
#include "slots.h"

/* parked (score 945): every instruction is there; the three callee-saved
 * registers holding the saved pad, the page address and the mode address are
 * assigned in another order (and one temporary differs after the switch). */
typedef struct {
    u8 pad0[0x44];
    f32 target[3];
    u8 pad50[4];
    s32 unk54;
} Camera;

extern s32 gDebugMode;
extern s32 gDebugTopCursor;
extern char gDebugCursorMark[]; /* the cursor mark */
extern s32 gDebugMenu1Cursor;
extern s32 gDebugMenu2Cursor;
extern s32 gDebugResult; /* the row a list page returns */
extern s32 gDebugCameraSavedPitch; /* the camera's unk54 while the target is shown */
extern u8 gFieldAreaMapOpen;
extern s8 gDebugFrameStepOn;
extern s8 gDebugInfoShow;
extern Camera camField;
extern u16 gFieldMap;
extern s32 gDebugShowAxes;
extern s8 gPerfShow;
extern s8 gDebugPrintSize;

extern s32 FieldGetState(void);
extern FieldPad *FieldPadRead(s32);
extern s32 NoteLogCountGet(void);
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
extern s32 DebugScenarioPage(void);
extern void DebugPerfPrint(void);
extern void DbgDrawAxes(double);

extern s32 DebugTopMenu(void);
extern s32 DebugMenu1(void);
extern s32 DebugMenu2(void);

s32 DebugGetMode(void) {
    return gDebugMode;
}

/* the top menu: the debug sub menus and tools */
s32 DebugTopMenu(void) {
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugTopCursor -= 1;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugTopCursor += 1;
        }
        if (gDebugTopCursor >= 7) {
            gDebugTopCursor = 0;
        }
        if (gDebugTopCursor < 0) {
            gDebugTopCursor = 6;
        }
    }
    njPrintC((gDebugTopCursor + 4) | 0x20000, gDebugCursorMark);
    njPrintC(0x20002, STR_0023BE68);
    njPrintC(0x30004, STR_0023BE78);
    njPrintC(0x30005, STR_0023BE88);
    njPrintC(0x30006, STR_0023BE98);
    njPrintC(0x30007, STR_0023BEA8);
    njPrintC(0x30008, STR_0023BEB8);
    njPrintC(0x30009, STR_0023BEC8);
    njPrintC(0x3000A, STR_0023BED0);
    return gDebugTopCursor + 1;
}

/* "DEBUG SUB MENU 1": camera, light, performance, program call, map jump, ... */
s32 DebugMenu1(void) {
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugMenu1Cursor -= 1;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugMenu1Cursor += 1;
        }
        if (gDebugMenu1Cursor >= 16) {
            gDebugMenu1Cursor = 0;
        }
        if (gDebugMenu1Cursor < 0) {
            gDebugMenu1Cursor = 15;
        }
    }
    njPrintC((gDebugMenu1Cursor + 4) | 0x20000, gDebugCursorMark);
    njPrintC(0x20002, STR_0023BEE0);
    njPrintC(0x30004, STR_0023BEF8);
    njPrintC(0x30005, STR_0023BF00);
    njPrintC(0x30006, STR_0023BF08);
    njPrintC(0x30007, STR_0023BF18);
    njPrintC(0x30008, STR_0023BF28);
    njPrintC(0x30009, STR_0023BF38);
    njPrintC(0x3000A, STR_0023BF40);
    njPrintC(0x3000B, STR_0023BF48);
    njPrintC(0x3000C, STR_0023BF50);
    njPrintC(0x3000D, STR_0023BF58);
    njPrintC(0x3000E, STR_0023BF60);
    njPrintC(0x3000F, STR_0023BF68);
    njPrintC(0x30010, STR_0023BF78);
    njPrintC(0x30011, STR_0023BF80);
    njPrintC(0x30012, STR_0023BF90);
    njPrintC(0x30013, STR_0023BF98);
    return gDebugMenu1Cursor + 1;
}

/* "DEBUG SUB MENU 2": sound, memory, display mode, file mode, ... */
s32 DebugMenu2(void) {
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugMenu2Cursor -= 1;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugMenu2Cursor += 1;
        }
        if (gDebugMenu2Cursor >= 18) {
            gDebugMenu2Cursor = 0;
        }
        if (gDebugMenu2Cursor < 0) {
            gDebugMenu2Cursor = 17;
        }
    }
    njPrintC((gDebugMenu2Cursor + 4) | 0x20000, gDebugCursorMark);
    njPrintC(0x20002, STR_0023BFA0);
    njPrintC(0x30004, STR_0023BFB8);
    njPrintC(0x30005, STR_0023BFC0);
    njPrintC(0x30006, STR_0023BFC8);
    njPrintC(0x30007, STR_0023BFD8);
    njPrintC(0x30008, STR_0023BFE8);
    njPrintC(0x30009, STR_0023BFF0);
    njPrintC(0x3000A, STR_0023C000);
    njPrintC(0x3000B, STR_0023C010);
    njPrintC(0x3000C, STR_0023C018);
    njPrintC(0x3000D, STR_0023C020);
    njPrintC(0x3000E, STR_0023C028);
    njPrintC(0x3000F, STR_0023C038);
    njPrintC(0x30010, STR_0023C048);
    njPrintC(0x30011, STR_0023C050);
    njPrintC(0x30012, STR_0023C060);
    njPrintC(0x30013, STR_0023C068);
    njPrintC(0x30014, STR_0023C070);
    njPrintC(0x30015, STR_0023C078);
    return gDebugMenu2Cursor + 1;
}

/* The debug menu, run by the main loop before the field itself. Pad port 2
 * works the menu: every page reads gFieldPad, which points at it meanwhile. */
void FieldDebugMenu(void) {
    FieldPad *pad;
    s32 area;
    s32 category;
    s32 item;
    if (FieldGetState() == 0) {
        gFieldPad->held = 0;
        gFieldPad->pressed = 0;
    }
    pad = gFieldPad;
    gFieldPad = FieldPadRead(0);
    if ((gFieldPad->held & 0x200) && (gFieldPad->pressed & 8)) {
        if (gDebugMode == 1) {
            gDebugMode = 0;
        } else {
            gDebugMode = 1;
            gFieldAreaMapOpen = 0;
        }
    }
    if ((gDebugMode == 0) && ((gFieldPad->held & 0x404) == 0x404)) {
        if (gDebugCameraSavedPitch == 0) {
            gDebugCameraSavedPitch = camField.unk54;
        }
        camField.unk54 = 0x3FED;
        njPrint(0x30004, STR_0023C080, camField.target[0]);
        njPrint(0x30005, STR_0023C090, camField.target[1]);
        njPrint(0x30006, STR_0023C0A0, camField.target[2]);
    } else if (gDebugCameraSavedPitch != 0) {
        camField.unk54 = gDebugCameraSavedPitch;
        gDebugCameraSavedPitch = 0;
    }
    if ((gDebugInfoShow != 0) && (gDebugMode == 0)) {
        njPrintC(0x30003, STR_0023C0B0);
        njPrint(0x30004, STR_0023C0C0, gFieldMap);
        if ((gFieldPad->held & 0x200) || (gDebugFrameStepOn == 1)) {
            njPrintC(0xF0003, STR_0023C0D8);
        }
        area = NoteLogCountGet();
        njPrint(0x190003, STR_0023C0E0, area);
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
        category = gDebugPage >> 8;
        item = gDebugPage & 0xFF;
        if (gFieldPad->held & 0x200) {
            if (gFieldPad->pressed & 0x20000) {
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
            gFieldPad = pad;
            return;
        }
        gFieldPad = pad;
        return;
    }
    gFieldPad = pad;
}

void DebugOverlayDraw(void) {
    if (gDebugShowAxes != 0) {
        DbgDrawAxes(100.0);
    }
    njPrintSize(gDebugPrintSize);
    if (gPerfShow == 1) {
        DebugPerfPrint();
    }
}
