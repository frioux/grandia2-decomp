#include "common.h"
#include "field_debug.h"

extern s32 D_002364F4;
extern char *D_002364F8[];
extern s32 D_00236520;
extern s32 D_00236524;
extern char D_0023C508[]; /* the cursor mark */
extern void func_001FBB58(s32);

void DebugProgramCallPage(void) {
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            D_002364F4 -= 1;
        }
        if (gFieldPad->pressed & 0x20) {
            D_002364F4 += 1;
        }
        if (D_002364F4 >= 2) {
            D_002364F4 = 0;
        }
        if (D_002364F4 < 0) {
            D_002364F4 = 1;
        }
        switch (D_002364F4) {
        case 0:
            if (gFieldPad->pressed & 0x40) {
                D_00236520 -= 1;
            }
            if (gFieldPad->pressed & 0x80) {
                D_00236520 += 1;
            }
            if (D_00236520 > 0) {
                D_00236520 = 0;
            }
            if (D_00236520 < 0) {
                D_00236520 = 0;
            }
            if (gFieldPad->pressed & 2) {
                if (D_00236520 == 0) {
                    func_001FBB58(D_00236524);
                }
            }
            break;
        case 1:
            if (D_00236520 == 0) {
                if (gFieldPad->pressed & 0x40) {
                    D_00236524 -= 1;
                }
                if (gFieldPad->pressed & 0x80) {
                    D_00236524 += 1;
                }
            }
            break;
        }
    }
    DebugPuts(0xA0002, STR_0023C718);
    DebugPuts((D_002364F4 + 4) | 0x10000, D_0023C508);
    DebugPrintf(0x20004, STR_0023C728, D_002364F8[D_00236520]);
    if (D_00236520 == 0) {
        DebugPrintf(0x20005, STR_0023C740, D_00236524);
    }
}
