#include "common.h"
#include "field_msg.h"

extern u8 *gMsgCursor; /* command or character being read */
extern u16 *gMsgMapIndex; /* the map's message index */
extern u8 *gMsgMapData;  /* the map's message data */

void MsgSystemReset(void);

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

extern u8 *gScriptVarBlock32; /* 32 bytes of script variables */
extern u8 *gScriptVarBlock16; /* 16 bytes of script variables */
extern s32 gFieldProgramArg;

void ScriptVarArea32Clear(void);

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

extern u8 *gMsgCursor; /* command or character being read */
extern s32 gChrTenantSpecialSounds[16];
extern s32 gChrTenantSpecialSounds2[16];
extern s32 gFieldProgramArg;

void ScriptVarClear(s8 which);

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

extern u8 *gScriptVars; /* the script variables */
extern u8 *gSaveMapNumber;
extern u8 *gSaveTimeOfDayPtr;
extern u8 *gSaveMenuSetPtr;
extern u8 *gSaveMembersPtr;
extern u8 *gSaveAreaPtr;
extern u8 *D_00236E54;
extern u8 *D_00236E58;
extern u8 *gScriptVarBlock32;
extern u8 *gScriptVarBlock16;
extern u8 *gSaveData; /* the saved game's state */
extern s8 gDebugEnabled;
extern s32 gFieldProgramArg;

s32 FieldIniMainFlagGet(void);
void ScriptVarWrite(u8 width, u16 offset, u32 value);
void MsgSystemReset(void);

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
    D_00236E54 = gSaveData + 0x528;
    D_00236E58 = gSaveData + 0x52A;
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
