/*
 * Resetting the message system and binding the script variables to a map's
 * data.
 */
#include "common.h"
#include "field_msg.h"

extern u8 *gMsgCursor; /* command or character being read */
extern u16 *gMsgMapIndex; /* the map's message index */
extern u8 *gMsgMapData;  /* the map's message data */
extern u8 *gScriptVarBlock32; /* 32 bytes of script variables */
extern u8 *gScriptVarBlock16; /* 16 bytes of script variables */
extern s32 gFieldProgramArg;
extern s32 gChrTenantSpecialSounds[16];
extern s32 gChrTenantSpecialSounds2[16];
extern u8 *gScriptVars; /* the script variables */
extern u8 *gSaveMapNumber;
extern u8 *gSaveTimeOfDayPtr;
extern u8 *gSaveMenuSetPtr;
extern u8 *gSaveMembersPtr;
extern u8 *gSaveAreaPtr;
extern u8 *gSaveSystemFlags4Ptr;
extern u8 *gSaveSystemFlags6Ptr;
extern u8 *gSaveData; /* the saved game's state */
extern s8 gDebugEnabled;
extern u8 gMsgWideFont;  /* wide font */
extern u8 gMsgTextColor;  /* text color */
extern u8 gMsgBoxKind;  /* kind of the open box */
extern u8 gMsgSoundWait;  /* waiting for a sound to load */
extern u16 gMsgCharDelay; /* frames per character */
extern u16 gMsgLineDelay; /* frames per line */
extern f32 gMsgScriptWait; /* script wait, in frames */
extern u16 gMsgAutoCloseTimer; /* frames until the message closes itself */
extern u16 D_00236EA8;
extern u8 gTextEdgeStyle;

void ScriptVarArea32Clear(void);
s32 FieldIniMainFlagGet(void);
void ScriptVarWrite(u8 width, u16 offset, u32 value);
void MsgPortraitsInit(void);
void MsgBoxesInit(void);

void MsgSystemReset(void);
void ScriptVarClear(s8 which);
void MsgStateInit(void);
void MsgReset(void);
void MsgWindowInit(void);

/* Points the message system at a map's message block (NULL: none): a word
 * with the data's offset, then the index of (id, offset / 8) pairs. */
void MsgSetMapData(u8 *block) {
    gMsgCursor = block;
    if (block != NULL) {
        gMsgMapIndex = (u16 *)(block + 4);
        gMsgMapData = block + *(u32 *)block;
    } else {
        gMsgMapIndex = (u16 *)0xFFFFFFFF;
        gMsgMapData = (u8 *)0xFFFFFFFF;
    }
    gMsgCursor = (u8 *)0xFFFFFFFF;
    MsgSystemReset();
}

/* Clears one of the blocks of script variables. */
void ScriptVarClear(s8 which) {
    s32 i;

    switch (which) {
    case 0:
        for (i = 0; i < 32; i++) {
            gScriptVarBlock32[i] = 0;
        }
        for (i = 0; i < 16; i++) {
            gScriptVarBlock16[i] = 0;
        }
        break;
    case 1:
        for (i = 0; i < 32; i++) {
            gScriptVarBlock32[i] = 0;
        }
        break;
    case 2:
        for (i = 0; i < 16; i++) {
            gScriptVarBlock16[i] = 0;
        }
        break;
    case 3:
        if (!(gFieldProgramArg & 1)) {
            ScriptVarArea32Clear();
        }
        break;
    }
}

/* forgets the last map's script variables and message position */
void MsgMapReset(void) {
    s32 i;

    if (!(gFieldProgramArg & 1)) {
        ScriptVarClear(0);
    }
    gMsgCursor = (u8 *)0xFFFFFFFF;
    for (i = 0; i < 16; i++) {
        gChrTenantSpecialSounds[i] = -1;
        gChrTenantSpecialSounds2[i] = -1;
    }
}

/* Points the script's variables into the game state and resets messages. */
void ScriptVarsBind(void) {
    s32 i;

    /* offsets into the save data */
    gScriptVars = gSaveData + 0x424;
    gSaveTimeOfDayPtr = gSaveData + 0x42A;
    gScriptVarBlock32 = gSaveData + 0x544;
    gScriptVarBlock16 = gSaveData + 0x564;
    gSaveMembersPtr = gSaveData + 0x524;
    gSaveMapNumber = gSaveData + 0x428;
    gSaveAreaPtr = gSaveData + 0x526;
    gSaveSystemFlags4Ptr = gSaveData + 0x528;
    gSaveSystemFlags6Ptr = gSaveData + 0x52A;
    gSaveMenuSetPtr = gSaveData + 0x42B;
    if (gDebugEnabled == 1 && !(gFieldProgramArg & 0x11)) {
        ScriptVarWrite(1, 8, FieldIniMainFlagGet());
    }
    for (i = 0; i < MSG_CHANNELS; i++) {
        gChannels[i].handle = -1;
        gChannels[i].sound = -1;
    }
    MsgSystemReset();
}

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
