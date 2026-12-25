/* parked (score 1065): everything matches but the end of the arguments case,
 * where the disc tail-calls func_0018D8E0 */
#include "common.h"
#include "field_debug.h"

extern s32 D_00236C30[]; /* a number per kind of script */
extern s16 D_00236C44;   /* script */
extern s16 D_00236C46;   /* editor mode: menu, command list, arguments */
extern s16 D_00236C4C;   /* commands in the script */
extern s16 D_00236C58;   /* menu line */
extern u8 *D_00236C48;   /* the script */
extern s32 D_0023AE68;
extern void CamScriptList(void);
extern void CamScriptEditArg(void);
extern void func_0018D748(void);
extern void func_0018D8E0(void);
extern void func_0018DA38(void);
extern void func_0018E548(void);
extern s32 func_0018E580(void);
extern s32 func_00207568(void);
extern void func_00213CA8(s32);
extern u8 *func_00213D18(s32);
extern s32 func_00213F20(void);

/* "CameraScript": plays and edits the camera scripts */
void DebugCameraScriptPage(void) {
    s32 kind;

    D_00236C48 = func_00213D18(D_00236C44);
    func_0018DA38();
    DebugPrintf(0xA0002, STR_0023F320);
    if (func_00207568() != 2) {
        D_00236C44 = 0;
        D_00236C46 = 0;
        func_0018E548();
        return;
    }
    DebugPrintf(0x30004, STR_0023F330, D_00236C44);
    if (D_00236C48 == NULL) {
        if (D_00236C44 > 0) {
            D_00236C44 -= 1;
        }
        return;
    }
    kind = func_00213F20();
    DebugPrintf(0xC0004, STR_0023F340, D_00236C4C);
    DebugPrintf(0x180004, STR_0023F350, D_00236C30[kind]);
    if (kind == 0 || kind == 3) {
        DebugPrintf(0x30005, STR_0023F360);
    } else {
        DebugPrintf(0x30005, STR_0023F368);
    }
    DebugPrintf(0x30006, STR_0023F370);
    DebugPrintf(0x30007, STR_0023F378);
    if (func_0018E580() != 0 || kind == 2) {
        DebugPuts(0x20004, STR_0023F388);
    }
    if (func_0018E580() == 0) {
        DebugPuts(0x20007, STR_0023F388);
    }
    switch (D_00236C46) {
    case 0:
        if (gFieldPad->held & 0x200) {
            if (gFieldPad->pressed & 0x10) {
                D_00236C58 -= 1;
                if (D_00236C58 < 5 && (func_0018E580() != 0 || kind == 2)) {
                    if (func_0018E580() != 0) {
                        D_00236C58 = 7;
                    } else {
                        D_00236C58 = 6;
                    }
                } else if (D_00236C58 < 4) {
                    if (func_0018E580() != 0) {
                        D_00236C58 = 7;
                    } else {
                        D_00236C58 = 6;
                    }
                }
            } else if (gFieldPad->pressed & 0x20) {
                D_00236C58 += 1;
                if (D_00236C58 >= 7 && func_0018E580() == 0) {
                    if (kind == 2) {
                        D_00236C58 = 5;
                    } else {
                        D_00236C58 = 4;
                    }
                } else if (D_00236C58 >= 8) {
                    if (kind == 2) {
                        D_00236C58 = 5;
                    } else {
                        D_00236C58 = 4;
                    }
                }
            }
            switch (D_00236C58) {
            case 4:
                if (gFieldPad->pressed & 0x40) {
                    D_00236C44 -= 1;
                    if (D_00236C44 < 0) {
                        D_00236C44 = 0;
                    }
                }
                if ((gFieldPad->pressed & 0x80) && func_00213D18(D_00236C44 + 1) != NULL) {
                    D_00236C44 += 1;
                }
                break;
            case 5:
                if ((gFieldPad->pressed & 0x80) || (gFieldPad->held & 2)) {
                    if (kind == 2) {
                        D_0023AE68 |= 1;
                    } else {
                        D_0023AE68 |= 2;
                        func_00213CA8(D_00236C44);
                    }
                }
                break;
            case 6:
                if ((gFieldPad->pressed & 0x80) || (gFieldPad->held & 2)) {
                    D_00236C46 = 1;
                }
                break;
            case 7:
                if (gFieldPad->held & 2) {
                    func_0018E548();
                    if (kind == 2) {
                        D_00236C58 = 5;
                    } else {
                        D_00236C58 = 4;
                    }
                }
                break;
            }
        }
        DebugPuts(D_00236C58 | 0x20000, STR_0023F390);
        break;
    case 1:
        CamScriptList();
        return func_0018D748();
    case 2:
        CamScriptEditArg();
        func_0018D748();
        return func_0018D8E0();
    }
}
