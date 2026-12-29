#include "common.h"
#include "field_debug.h"

extern char *gDebugOffOn[]; /* off, on */
extern s32 D_00236550; /* cursor */
extern s32 D_00236554;
extern s32 D_00236558;
extern u8 D_00239800;
extern s8 D_00239802;
extern s8 D_00239803;
extern s8 D_0023980A;
extern s8 D_0023980C;
extern s32 D_002397F0;
extern s32 gBackColor;
extern s32 D_00239820;
extern char D_0023C168[]; /* the cursor mark */
extern void EvtScnrFlagSet(s32, s32);
extern s32 EvtScnrFlagGet(s32);

/* "DISP": switches for what is drawn */
void DebugDispPage(void) {
    s32 flags;
    s32 bit;
    u64 flag; /* a 64-bit local: with s32 the registers come out differently */

    D_00236558 = D_00239803;
    D_00236554 = D_00239802;
    flags = D_0023980C;
    DebugPrintf(0xA0002, STR_0023C898);
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            D_00236550 -= 1;
        }
        if (gFieldPad->pressed & 0x20) {
            D_00236550 += 1;
        }
        if (D_00236550 >= 9) {
            D_00236550 = 0;
        }
        if (D_00236550 < 0) {
            D_00236550 = 8;
        }
        switch (D_00236550) {
        case 0:
            if (gFieldPad->pressed & 0x40) {
                D_00236554 -= 1;
            }
            if (gFieldPad->pressed & 0x80) {
                D_00236554 += 1;
            }
            if (D_00236554 < 0) {
                D_00236554 = 2;
            }
            if (D_00236554 >= 3) {
                D_00236554 = 0;
            }
            D_00239802 = D_00236554;
            break;
        case 1:
            if (gFieldPad->pressed & 0xC0) {
                D_00239800 ^= 1;
            }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
            bit = 1 << (D_00236550 - 2);
            if (gFieldPad->pressed & 0xC0) {
                if (flags & bit) {
                    flags &= ~bit;
                } else {
                    flags |= bit;
                }
            }
            break;
        case 6:
            if (gFieldPad->pressed & 0xC0) {
                if (D_0023980A != 0) {
                    D_0023980A = 0;
                } else {
                    D_0023980A = 1;
                }
            }
            break;
        case 7:
            if (gFieldPad->pressed & 0x80) {
                D_002397F0 += 1;
                if (D_002397F0 >= 3) {
                    D_002397F0 = 0;
                }
            } else if (gFieldPad->pressed & 0x40) {
                D_002397F0 -= 1;
                if (D_002397F0 < 0) {
                    D_002397F0 = 2;
                }
            }
            break;
        case 8:
            if (gFieldPad->pressed & 0xC0) {
                if (EvtScnrFlagGet(0x8D8) != 0) {
                    EvtScnrFlagSet(0x8D8, 0);
                } else {
                    EvtScnrFlagSet(0x8D8, 1);
                }
            }
            break;
        }
    }
    DebugPuts((D_00236550 + 5) | 0x10000, D_0023C168);
    DebugPrintf(0x20006, STR_0023C8A8, gDebugOffOn[D_00239800 & 1]);
    D_0023980C = flags;
    DebugPrintf(0x20007, STR_0023C8B8, gDebugOffOn[flags & 1]);
    DebugPrintf(0x20008, STR_0023C8C8, gDebugOffOn[(flags >> 1) & 1]);
    DebugPrintf(0x20009, STR_0023C8D8, gDebugOffOn[(flags >> 2) & 1]);
    DebugPrintf(0x2000A, STR_0023C8E8, gDebugOffOn[(flags >> 3) & 1]);
    DebugPrintf(0x2000B, STR_0023C8F8, gDebugOffOn[D_0023980A & 1]);
    DebugPrintf(0x2000C, STR_0023C910, D_002397F0);
    flag = EvtScnrFlagGet(0x8D8);
    DebugPrintf(0x2000D, STR_0023C920, gDebugOffOn[flag & 1]);
    DebugPrintf(0x2000E, STR_0023C930, gBackColor);
    DebugPrintf(0x2000F, STR_0023C948, D_00239820);
}
