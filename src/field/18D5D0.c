#include "common.h"
#include "field_debug.h"

extern s16 D_00236C46;     /* editor mode */
extern s16 D_00236C54;     /* argument shown */
extern s16 D_00236C56;     /* argument count */
extern s8 gScriptArgKinds[];    /* argument kinds */
extern u8 *D_00246720;     /* the command being edited */
extern char D_0023F390[];

/* edits one argument of a camera script command */
void CamScriptEditArg(void) {
    s32 step = 0;

    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            D_00236C54 -= 1;
            if (D_00236C54 < 0) {
                D_00236C54 = D_00236C56 - 1;
            }
        } else if (gFieldPad->pressed & 0x20) {
            D_00236C54 += 1;
            if (D_00236C56 - 1 < D_00236C54) {
                D_00236C54 = 0;
            }
        } else if (gFieldPad->pressed & 0x80) {
            step = 1;
        } else if (gFieldPad->pressed & 0x40) {
            step = -1;
        } else if (gFieldPad->pressed & 2) {
            D_00236C46 = 1;
        }
        if (step != 0) {
            switch (gScriptArgKinds[D_00236C54]) {
            case 0:
                *(f32 *)(D_00246720 + D_00236C54 * 4 + 4) += step;
                break;
            case 1:
                *(s32 *)(D_00246720 + D_00236C54 * 4 + 4) += step;
                break;
            }
        }
    }
    njPrintC((D_00236C54 + 0x18) | 0x20000, D_0023F390);
}
