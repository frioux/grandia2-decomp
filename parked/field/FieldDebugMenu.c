/* parked (score 1260): every instruction is there; the three callee-saved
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
extern s32 func_00207568(void);
extern DebugPad *func_00206718(s32);
extern s32 func_00207758(void);
extern void DebugErrorPage(void);
extern void DebugMem2Page(void);
extern void func_00178040(void);
extern void func_00178338(void);
extern void func_00179DF8(void);
extern void func_0017B0D8(void);
extern void func_0017B878(void);
extern void func_0017BA88(void);
extern void func_0017C798(void);
extern void func_0017CC48(void);
extern void func_0017D0D0(void);
extern void func_0017DD68(void);
extern void func_0017E730(void);
extern void func_0017ED68(void);
extern void func_00180AE0(void);
extern void func_001816D0(void);
extern void func_001823E8(void);
extern void func_00183580(void);
extern void func_001839D8(void);
extern void func_00183DA0(void);
extern void func_00185B40(void);
extern void func_00186528(void);
extern void func_00186658(void);
extern void func_00188D10(void);
extern void func_0018A758(void);
extern void func_0018B240(void);
extern void func_0018B6D0(void);
extern void func_0018BDA8(void);
extern void func_0018C420(void);
extern void func_0018C890(void);
extern void func_0018CE18(void);
extern void func_0018E9D0(void);
extern void func_0018EDE8(void);
extern void func_0018F580(void);
extern void func_0018FB70(void);
extern void func_001901C0(void);
extern void func_00190D80(void);
extern s32 DebugTopMenu(void);
extern s32 DebugMenu1(void);
extern s32 DebugMenu2(void);
extern s32 func_001840E8(void);

/* The debug menu, run by the main loop before the field itself. Pad port 2
 * works the menu: every page reads gFieldPad, which points at it meanwhile. */
void FieldDebugMenu(void) {
    DebugPad *pad;
    s32 area;

    if (func_00207568() == 0) {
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
    if (gDebugMode == 0 && (gFieldPad->held & 0x404) == 0x404) {
        if (D_0023646C == 0) {
            D_0023646C = D_00239DB8.unk54;
        }
        D_00239DB8.unk54 = 0x3FED;
        DebugPrintf(0x30004, STR_0023C080, D_00239DB8.target[0]);
        DebugPrintf(0x30005, STR_0023C090, D_00239DB8.target[1]);
        DebugPrintf(0x30006, STR_0023C0A0, D_00239DB8.target[2]);
    } else if (D_0023646C != 0) {
        D_00239DB8.unk54 = D_0023646C;
        D_0023646C = 0;
    }
    if (D_00239800 != 0 && gDebugMode == 0) {
        DebugPuts(0x30003, STR_0023C0B0);
        DebugPrintf(0x30004, STR_0023C0C0, gFieldMap);
        if ((gFieldPad->held & 0x200) || D_002397FF == 1) {
            DebugPuts(0xF0003, STR_0023C0D8);
        }
        area = func_00207758();
        DebugPrintf(0x190003, STR_0023C0E0, area);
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
            func_00179DF8();
            break;
        case 0x102:
            func_0017ED68();
            break;
        case 0x103:
            func_0017B0D8();
            break;
        case 0x104:
            func_0017B878();
            break;
        case 0x105:
            func_0017BA88();
            break;
        case 0x106:
            func_0017C798();
            break;
        case 0x107:
            func_0017DD68();
            break;
        case 0x108:
            func_001823E8();
            break;
        case 0x109:
            func_0017D0D0();
            break;
        case 0x10A:
            func_00185B40();
            break;
        case 0x10B:
            func_0018B6D0();
            break;
        case 0x10C:
            func_0018BDA8();
            break;
        case 0x10D:
            func_0018C890();
            break;
        case 0x10E:
            func_001901C0();
            break;
        case 0x10F:
            func_00190D80();
            break;
        case 0x110:
            func_00186528();
            break;
        case 0x200:
            gDebugResult = DebugMenu2();
            break;
        case 0x201:
            func_00180AE0();
            break;
        case 0x202:
            func_001839D8();
            break;
        case 0x203:
            func_001816D0();
            break;
        case 0x204:
            func_00183DA0();
            break;
        case 0x205:
            func_00183580();
            break;
        case 0x206:
            func_0017CC48();
            break;
        case 0x207:
            func_00188D10();
            break;
        case 0x208:
            func_0018A758();
            break;
        case 0x209:
            DebugErrorPage();
            break;
        case 0x20A:
            func_0018C420();
            break;
        case 0x20B:
            func_0018CE18();
            break;
        case 0x20C:
            func_0018E9D0();
            break;
        case 0x20D:
            func_00186658();
            break;
        case 0x20E:
            func_0018EDE8();
            break;
        case 0x20F:
            func_0018F580();
            break;
        case 0x210:
            func_0018B240();
            break;
        case 0x211:
            DebugMem2Page();
            break;
        case 0x212:
            func_0018FB70();
            break;
        case 0x300:
        case 0x301:
            break;
        case 0x400:
            func_00178040();
            break;
        case 0x500:
            func_00178338();
            break;
        case 0x600:
            func_0017E730();
            break;
        case 0x700:
        case 0x701:
        case 0x702:
        case 0x703:
        case 0x704:
        case 0x705:
        case 0x706:
            gDebugResult = func_001840E8();
            break;
        default:
            gDebugPage = 0;
            break;
        }
        if (gFieldPad->held & 0x200) {
            if (gFieldPad->pressed & 0x20000) {
                s32 category = gDebugPage >> 8;
                s32 item = gDebugPage & 0xFF;

                if (category == 0 || item == 0) {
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
    gFieldPad = pad;
}
