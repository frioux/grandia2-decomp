#include "common.h"
#include "field_debug.h"

extern s8 D_00236B7D;
extern s8 D_002397E8;
extern s8 gFieldMenuOpen;
extern s8 D_00246600;

void func_00188CE8(void) {
    D_00246600 = 0;
    D_002397E8 = 0;
    gFieldMenuOpen = 0;
    D_00236B7D = 0;
}

extern s32 D_00246634;
extern s32 D_00246638;
extern s32 D_0024663C;
extern s32 D_002397F8;
extern char *D_00236B80[];
extern void func_00212F98(f32);
extern f32 func_00212FA8(void);
extern void func_00213000(f32);
extern f32 func_00213010(void);

void DebugPeripheralPage(void) {
    f32 value;

    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            D_00246634 -= 1;
        }
        if (gFieldPad->pressed & 0x20) {
            D_00246634 += 1;
        }
        if (D_00246634 >= 3) {
            D_00246634 = 0;
        }
        if (D_00246634 < 0) {
            D_00246634 = 2;
        }
        switch (D_00246634) {
        case 0:
            D_0024663C = 0;
            D_00246638 = D_002397F8;
            if (gFieldPad->pressed & 0x40) {
                D_00246638 -= 1;
            }
            if (gFieldPad->pressed & 0x80) {
                D_00246638 += 1;
            }
            if (D_00246638 < 0) {
                D_00246638 = 0;
            }
            if (D_00246638 >= 3) {
                D_00246638 = 2;
            }
            D_002397F8 = D_00246638;
            break;
        case 1:
            D_0024663C = D_00246634;
            value = func_00213010();
            if (gFieldPad->pressed & 0x40) {
                value -= 0.1f;
            }
            if (gFieldPad->pressed & 0x80) {
                value += 0.1f;
            }
            func_00213000(value);
            break;
        case 2:
            D_0024663C = D_00246634;
            value = func_00212FA8();
            if (gFieldPad->pressed & 0x40) {
                value -= 1.0f;
            }
            if (gFieldPad->pressed & 0x80) {
                value += 1.0f;
            }
            func_00212F98(value);
            break;
        }
    }
    DebugPuts(0x50003, STR_0023E988);
    DebugPuts((D_0024663C + 4) | 0x10000, STR_0023E998);
    DebugPrintf(0x50004, STR_0023E9A0, D_00236B80[D_002397F8]);
    DebugPrintf(0x50005, STR_0023E9C0, func_00213010());
    DebugPrintf(0x50006, STR_0023E9E0, func_00212FA8());
}
