#include "common.h"
#include "field_msg.h"

extern u8 D_00236DFD;    /* result of the script's last condition */
extern u8 *D_00236E34;   /* the map's message data */

u8 *func_00192618(u8 *p, u16 *value); /* reads a little-endian u16 */

/* Script command 3: jumps. The high nibble of the first operand says how. */
u8 *MsgCommandJump(u8 *p) {
    u16 offset;
    u8 op;

    op = *p;
    p = func_00192618(p + 1, &offset);
    switch (op >> 4) {
    case 0: /* return */
        if (gWin.scriptReturn[1] != (u8 *)-1) {
            p = gWin.scriptReturn[1];
            gWin.scriptReturn[1] = (u8 *)-1;
        } else {
            p = gWin.scriptReturn[0];
            gWin.scriptReturn[0] = gWin.scriptReturn[1];
        }
        break;
    case 1: /* if the condition is false */
        if (D_00236DFD == 0) {
            D_00236DFD = 1;
            p = D_00236E34 + (((op & 0xF) << 16) + offset);
        }
        break;
    case 3: /* call */
        if (gWin.scriptReturn[0] == (u8 *)-1) {
            gWin.scriptReturn[0] = p;
        } else {
            gWin.scriptReturn[1] = p;
        }
    case 2: /* jump */
        p = D_00236E34 + (((op & 0xF) << 16) + offset);
        break;
    }
    return p;
}
