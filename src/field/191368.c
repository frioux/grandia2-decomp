#include "common.h"
#include "field_msg.h"

extern u8 D_00236DF8;  /* wide font */
extern u8 D_00236DF9;  /* text color */
extern u8 D_00236E09;  /* kind of the open box */
extern u8 *D_00236E24; /* command or character being read */
extern u8 D_00236E8F;  /* waiting for a sound to load */
extern u16 D_00236E96; /* frames per character */
extern u16 D_00236E98; /* frames per line */
extern f32 D_00236EA0; /* script wait, in frames */
extern u16 D_00236EA4; /* frames until the message closes itself */
extern u16 D_00236EA8;
extern u8 D_00237290;

void MsgStateInit(void);
void MsgReset(void);
void MsgWindowInit(void);
void MsgPortraitsInit(void);
void MsgBoxesInit(void);

void MsgSystemReset(void) {
    s32 i;

    MsgStateInit();
    MsgReset();
    MsgBoxesInit();
    MsgWindowInit();
    MsgPortraitsInit();
    gMsg.unk6 = 0;
    gMsg.forcedBox = 0;
    D_00236E24 = (u8 *)-1;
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
    D_00236EA0 = 0;
    D_00236E8F = 0;
    D_00236EA8 = 0xFFFF;
    D_00236DF9 = 0xF;
}

void MsgReset(void) {
    gMsg.id = MSG_NONE;
    gMsg.flags = MSG_RUN_ON_REQUEST;
    gMsg.savedPortrait = 0xFF;
    gMsg.savedWait = 0xFF;
    gMsg.unk6 = 0;
    gMsg.savedColor = 0xF;
    gMsg.forcedBox = 0;
    D_00236E8F = 0;
    D_00236EA8 = 0xFFFF;
    D_00236EA4 = 0;
    D_00237290 = 0;
}

void MsgWindowInit(void) {
    gWin.state = WIN_CLOSED;
    D_00236E96 = 1;
    D_00236E98 = 2;
    gWin.choiceCount = 0;
    D_00236DF8 = 0;
    D_00236DF9 = 0xF;
    D_00236E09 = 0xFF;
}

s32 func_00191500(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}
