#include "common.h"
#include "field_msg.h"

extern u8 gMsgWideFont;  /* wide font */
extern u8 gMsgTextColor;  /* text color */
extern u8 gMsgBoxKind;  /* kind of the open box */
extern u8 *gMsgCursor; /* command or character being read */
extern u8 gMsgSoundWait;  /* waiting for a sound to load */
extern u16 gMsgCharDelay; /* frames per character */
extern u16 gMsgLineDelay; /* frames per line */
extern f32 gMsgScriptWait; /* script wait, in frames */
extern u16 gMsgAutoCloseTimer; /* frames until the message closes itself */
extern u16 D_00236EA8;
extern u8 gTextEdgeStyle;

void MsgStateInit(void);
void MsgReset(void);
void MsgWindowInit(void);
void MsgPortraitsInit(void);
void MsgBoxesInit(void);

/* clears the message state, boxes, window, portraits and sound channels */
void MsgSystemReset(void) {
    s32 i;

    MsgStateInit();
    MsgReset();
    MsgBoxesInit();
    MsgWindowInit();
    MsgPortraitsInit();
    gMsg.unk6 = 0;
    gMsg.forcedBox = 0;
    gMsgCursor = (u8 *)-1;
    gWin.scriptReturn[0] = (u8 *)-1;
    gWin.scriptReturn[1] = (u8 *)-1;
    for (i = 2; i < MSG_CHANNELS; i++) {
        gChannels[i].handle = -1;
        gChannels[i].sound = -1;
    }
}

void MsgStateInit(void) {
    gMsg.id = MSG_NONE;
    gMsg.flags = MSG_RUN_ON_REQUEST;
    gMsg.savedPortrait = 0xFF;
    gMsg.script = 0;
    gMsgScriptWait = 0;
    gMsgSoundWait = 0;
    D_00236EA8 = 0xFFFF;
    gMsgTextColor = 0xF;
}

void MsgReset(void) {
    gMsg.id = MSG_NONE;
    gMsg.flags = MSG_RUN_ON_REQUEST;
    gMsg.savedPortrait = 0xFF;
    gMsg.savedWait = 0xFF;
    gMsg.unk6 = 0;
    gMsg.savedColor = 0xF;
    gMsg.forcedBox = 0;
    gMsgSoundWait = 0;
    D_00236EA8 = 0xFFFF;
    gMsgAutoCloseTimer = 0;
    gTextEdgeStyle = 0;
}

void MsgWindowInit(void) {
    gWin.state = WIN_CLOSED;
    gMsgCharDelay = 1;
    gMsgLineDelay = 2;
    gWin.choiceCount = 0;
    gMsgWideFont = 0;
    gMsgTextColor = 0xF;
    gMsgBoxKind = 0xFF;
}

s32 MsgSystemTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}
