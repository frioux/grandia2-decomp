#include "common.h"

extern s32 D_0023A358;
extern u8 D_00236DFD; /* the script's condition */

u8 *MsgReadU16(u8 *p, u16 *value);
void EvtScnrFlagSet(s32 flag, s32 value); /* writes a game flag */
s32 EvtScnrFlagGet(s32 flag);             /* reads one */

s32 func_00192400(s32 arg0) {
    u32 temp_a0;

    temp_a0 = arg0 & 0xFFFF;
    return ((s32) *(u8 *)((u8 *)((D_0023A358 + (temp_a0 >> 3))) + 0x574) >> (~temp_a0 & 7)) & 1;
}

/* Script code 0x0B: clears, sets or tests a game flag. */
u8 *ScriptFlagOp(u8 *p) {
    u16 operand;
    s32 flag;
    u32 op;

    p = MsgReadU16(p, &operand);
    op = operand;
    flag = op & 0x1FFF;
    op >>= 13;
    switch (op) {
    case 0:
        EvtScnrFlagSet(flag, 0);
        break;
    case 1:
        EvtScnrFlagSet(flag, 1);
        break;
    case 2: /* condition and not flag */
        if (D_00236DFD == 1) {
            if (EvtScnrFlagGet(flag)) {
                D_00236DFD = 0;
            } else {
                D_00236DFD = 1;
            }
        }
        break;
    case 3: /* condition and flag */
        if (D_00236DFD == 1) {
            if (EvtScnrFlagGet(flag)) {
                D_00236DFD = 1;
            } else {
                D_00236DFD = 0;
            }
        }
        break;
    case 4:
        EvtScnrFlagGet(flag);
        break;
    }
    return p;
}
