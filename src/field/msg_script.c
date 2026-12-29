/*
 * Running a message script: stepping it, requests for one, and finding it,
 * after this file's copies of the vector helpers.
 */
#include "common.h"
#include "field_vec.h"
#include "field_msg.h"
#include "slots.h"

extern u8 gEvtScnrCondition;    /* result of the script's last condition */
extern u8 *gMsgMapData;   /* the map's message data */
/* The interpreter's working copy of the message's state. */
extern u8 gMsgWideFont;  /* wide font */
extern u8 gMsgTextColor;  /* text color */
extern u8 gMsgScriptWaitState;  /* window state the script waits on */
extern u8 gMsgScriptDone;  /* script done */
extern u8 gMsgBoxSetupKind;  /* saved portrait */
extern u8 gMsgForcedBox;  /* forced box */
extern u8 *gMsgCursor; /* command or character being read */
extern u8 gMsgSoundWait;    /* waiting for a sound to load */
extern u16 gMsgSoundWaitHandle;   /* handle waited on */
extern u8 gMsgSoundWaitRelayout;    /* lay out more text once it has loaded */
extern f32 gMsgScriptWait;   /* script wait, in frames */
extern u8 *gSaveData;   /* the game's save data */
extern u8 gFieldMenuOpen;
extern s32 gFieldPlayFrames;
extern u16 gMsgAutoCloseTimer; /* frames until the message closes itself */
extern u16 *gMsgMapIndex;  /* the map's message index */

u8 *EvtScnrReadU16(u8 *p, u16 *value); /* reads a little-endian u16 */
void MsgRunCommands(void);
void MsgBoxesClose(void);
void MsgPortraitsInit(void);
void MsgTextClear(s32 which);
void MsgClose(void);
void MsgReset(void);

void MsgStepScript(s32 fromRequest);
u8 *EvtScnrFind(u16 id);

#define BTypeSize MsgCommandTypeSize
#define VEC_SUFFIX B
#include "field_vec_funcs.h"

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

/* Runs a script that is not one of the map's messages, as message 0. */
s32 MsgRunScript(u8 *script, u8 force) {
    if (gMsg.id != MSG_NONE) {
        MsgClose();
    }
    MsgReset();
    gMsg.id = 0;
    gMsg.forcedBox = force;
    gMsg.script = script;
    return 0;
}

/* The address of message `id`'s script, or -1. */
u8 *EvtScnrFind(u16 id) {
    u16 *entry;
    u16 found;
    u16 offset;

    entry = gMsgMapIndex;
    if (entry == (u16 *)-1) {
    fail:
        return (u8 *)-1;
    }
    while (1) {
        found = *entry++;
        offset = *entry++;
        if (offset == 0xFFFF) {
            goto fail;
        }
        if (found == id) {
            return gMsgMapData + offset * 8;
        }
    }
}
