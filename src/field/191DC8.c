#include "common.h"
#include "field_msg.h"

extern u8 *gScriptVars; /* the script variables */

extern u8 gMsgBoxKind;  /* kind of the open box */
extern u8 *gMsgCursor; /* command or character being read */
void func_001956E8(s32 arg0);
void MsgBoxesClose(void);
void MsgPortraitsInit(void);
void MsgPageDismiss(void);
void func_00191DC8(void);

void func_00191DC8(void) {
}

/* Ends the message: the script is over and the window and boxes close. */
void MsgClose(void) {
    gMsgCursor = (u8 *)-1;
    gWin.state = WIN_CLOSED;
    gMsg.flags |= MSG_SCRIPT_DONE;
    gMsgBoxKind = 0xFF;
    func_001956E8(0);
    if ((gBoxes[0].flags & BOX_CLOSING) || (gBoxes[1].flags & BOX_CLOSING)) {
        MsgBoxesClose();
        MsgPortraitsInit();
        MsgPageDismiss();
    }
    func_00191DC8();
}

/* The value of the variable of 1, 2 or 4 bytes at `offset`. The third
 * argument is only the result's initial value: other widths return it. */
u32 ScriptVarRead(u8 width, u16 offset, u32 value) {
    switch (width) {
    case 0:
        value = gScriptVars[offset];
        break;
    case 1:
        value = gScriptVars[offset] << 8;
        value |= gScriptVars[offset + 1];
        break;
    case 2:
        value = gScriptVars[offset] << 24;
        value |= gScriptVars[offset + 1] << 16;
        value |= gScriptVars[offset + 2] << 8;
        value |= gScriptVars[offset + 3];
        break;
    }
    return value;
}

/* Compares a variable with `value`; `op` picks the comparison. */
s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op) {
    u32 variable;

    switch (width) {
    case 0:
        variable = gScriptVars[offset];
        break;
    case 1:
        variable = gScriptVars[offset] << 8;
        variable |= gScriptVars[offset + 1];
        break;
    case 2:
        variable = gScriptVars[offset] << 24;
        variable |= gScriptVars[offset + 1] << 16;
        variable |= gScriptVars[offset + 2] << 8;
        variable |= gScriptVars[offset + 3];
        break;
    }
    switch (op) {
    case 0:
        return variable == value;
    case 1:
        return variable != value;
    case 2:
        return value < variable;
    case 3:
        return variable >= value;
    case 4:
        return variable < value;
    case 5:
        return value >= variable;
    }
    return 0;
}

void ScriptVarWrite(u8 width, u16 offset, u32 value) {
    switch (width) {
    case 0:
        gScriptVars[offset] = value;
        break;
    case 1:
        gScriptVars[offset] = value >> 8;
        gScriptVars[offset + 1] = value;
        break;
    case 2:
        gScriptVars[offset] = value >> 24;
        gScriptVars[offset + 1] = value >> 16;
        gScriptVars[offset + 2] = value >> 8;
        gScriptVars[offset + 3] = value;
        break;
    }
}
