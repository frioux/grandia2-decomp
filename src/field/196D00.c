#include "common.h"
#include "field_msg.h"

extern u8 gEvtScnrCondition;    /* result of the script's last condition */
extern u8 *gMsgMapData;   /* the map's message data */

u8 *EvtScnrReadU16(u8 *p, u16 *value); /* reads a little-endian u16 */

/* Script command 3: jumps. The high nibble of the first operand says how. */
u8 *EvtScnrOpJump(u8 *p) {
    u16 offset;
    u8 op;

    op = *p;
    p = EvtScnrReadU16(p + 1, &offset);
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
        if (gEvtScnrCondition == 0) {
            gEvtScnrCondition = 1;
            p = gMsgMapData + (((op & 0xF) << 16) + offset);
        }
        break;
    case 3: /* call */
        if (gWin.scriptReturn[0] == (u8 *)-1) {
            gWin.scriptReturn[0] = p;
        } else {
            gWin.scriptReturn[1] = p;
        }
    case 2: /* jump */
        p = gMsgMapData + (((op & 0xF) << 16) + offset);
        break;
    }
    return p;
}

/* The interpreter's working copy of the message's state. */
extern u8 gMsgWideFont;  /* wide font */
extern u8 gMsgTextColor;  /* text color */
extern u8 gMsgScriptWaitState;  /* window state the script waits on */
extern u8 gMsgScriptDone;  /* script done */
extern u8 gMsgBoxSetupKind;  /* saved portrait */
extern u8 gMsgForcedBox;  /* forced box */
extern u8 *gMsgCursor; /* command or character being read */

void MsgRunCommands(void);

static inline void msgLoad(void) {
    gMsgScriptDone = (gMsg.flags >> 1) & 1;
    gMsgWideFont = (gMsg.flags >> 2) & 1;
    gMsgTextColor = gMsg.savedColor;
    gMsgBoxSetupKind = gMsg.savedPortrait;
    gMsgScriptWaitState = gMsg.savedWait;
    gMsgForcedBox = gMsg.forcedBox;
    gMsgCursor = gMsg.script;
}

void MsgStepScript(s32 runOnRequest) {
    msgLoad();
    if (gMsgScriptDone != 0) {
        gMsg.id = MSG_NONE;
    } else {
        MsgRunCommands();
        if ((gMsg.flags >> 1) & 1) {
            gMsgScriptDone = 1;
            if (gMsg.flags & MSG_RUN_ON_REQUEST) {
                gMsg.id = MSG_NONE;
            }
        } else {
            if (runOnRequest != 0) {
                gMsg.flags &= 0xF9;
            } else {
                gMsg.flags &= 0xF8;
            }
            gMsg.flags |= gMsgScriptDone << 1;
            gMsg.flags |= gMsgWideFont << 2;
            gMsg.savedColor = gMsgTextColor;
            gMsg.savedPortrait = gMsgBoxSetupKind;
            gMsg.savedWait = gMsgScriptWaitState;
            gMsg.script = gMsgCursor;
        }
    }
}
