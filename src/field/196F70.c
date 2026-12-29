#include "common.h"
#include "field_msg.h"

extern u8 gMsgScriptWaitState;    /* window state the script waits on */
extern u8 gMsgSoundWait;    /* waiting for a sound to load */
extern u16 gMsgSoundWaitHandle;   /* handle waited on */
extern u8 gMsgSoundWaitRelayout;    /* lay out more text once it has loaded */
extern f32 gMsgScriptWait;   /* script wait, in frames */
extern u8 *gSaveData;   /* the game's save data */

void MsgBoxesClose(void);
void MsgPortraitsInit(void);

void MsgStepScript(s32 fromRequest);

/* The script's frame: waits for timers, sounds and the window, then runs. */
void MsgScriptTick(void) {
    SdStatus status;

    if (EvtScnrFlagGet(0x8CA)) {
        if (gMsgScriptWait > 0) {
            gMsgScriptWait -= 1.2f;
            return;
        }
        gMsgScriptWait = 0;
    } else if (gMsgScriptWait != 0) {
        gMsgScriptWait -= 1.0f;
        return;
    }
    if (gMsgSoundWait) {
        sdGetStatus(gChannels[gMsgSoundWaitHandle].handle, &status);
        if (status.state == SD_LOADING) {
            return;
        }
        if (status.state == SD_READY) {
            if (gMsgSoundWaitRelayout) {
                gWin.flags = (gWin.flags & ~WIN_TIMER) | WIN_LAYOUT;
            }
            gMsgSoundWait = 0;
        }
    }
    if (gMsg.id != MSG_NONE) {
        if (gMsg.savedWait != 0xFF) {
            u8 state = gMsgScriptWaitState = gWin.state;

            if (state != WIN_CLOSED) {
                return;
            }
            gMsg.savedWait = state;
            MsgBoxesClose();
            MsgPortraitsInit();
        }
        if (gMsg.flags & MSG_RUN_ON_REQUEST) {
            MsgStepScript(0);
        } else {
            MsgStepScript(1);
        }
    } else {
        gSaveData[0x22] &= 0x7F;
    }
}

extern u8 gFieldMenuOpen;
extern s32 gFieldPlayFrames;
extern u16 gMsgAutoCloseTimer; /* frames until the message closes itself */
extern FieldPad *gFieldPad;

void MsgTextClear(s32 arg0);
void MsgBoxesClose(void);
void MsgClose(void);
void MsgReset(void);
u8 *EvtScnrFind(u16 id);

s32 MsgRequest(u16 id, u8 box) {
    s32 busy = 0;
    u8 *script;
    s32 result;

    if (EvtScnrFlagGet(0x8C5) != 0) {
        busy = 1;
    }
    if (gFieldMenuOpen != 0) {
        busy = 1;
    }
    if (gMsg.id != MSG_NONE) {
        if ((gMsg.id & 0xF000) != 0xE000) {
            busy = 1;
        } else if (gMsg.id == 0xE000 && (id & 0xF000) == 0xE000) {
            if (gFieldPlayFrames < 10) {
                busy = 1;
            }
        } else if (gMsg.id == id) {
            busy = 1;
        }
    }
    if (busy == 1) {
        if (gMsg.forcedBox == 0) {
            return 2;
        }
        MsgClose();
    }
    if ((gMsg.id & 0xF000) == 0xE000) {
        MsgTextClear(2);
        MsgBoxesClose();
        gMsg.id = MSG_NONE;
        gWin.state = WIN_CLOSED;
    }
    gSaveData[0x22] &= 0x7F;
    script = EvtScnrFind(id);
    if ((u32)script == 0xFFFFFFFF) {
        result = 3;
    } else {
        gFieldPad->pressed = 0;
        MsgReset();
        gMsg.id = id;
        gMsg.forcedBox = box;
        gMsg.script = script;
        gWin.flags = 0;
        result = 0;
        if ((id & 0xF000) == 0xE000) {
            gMsgAutoCloseTimer = 60;
        }
    }
    return result;
}
