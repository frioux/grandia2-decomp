#include "common.h"
#include "field_msg.h"

extern u8 *D_00236E24; /* command or character being read */
extern u16 *D_00236E30; /* the map's message index */
extern u8 *D_00236E34;  /* the map's message data */

void MsgSystemReset(void);

/* Points the message system at a map's message block (NULL: none): a word
 * with the data's offset, then the index of (id, offset / 8) pairs. */
void MsgSetMapData(u8 *block) {
    D_00236E24 = block;
    if (block != NULL) {
        D_00236E30 = (u16 *)(block + 4);
        D_00236E34 = block + *(u32 *)block;
    } else {
        D_00236E30 = (u16 *)0xFFFFFFFF;
        D_00236E34 = (u8 *)0xFFFFFFFF;
    }
    D_00236E24 = (u8 *)0xFFFFFFFF;
    MsgSystemReset();
}

extern u8 *D_00236E5C; /* 32 bytes of script variables */
extern u8 *D_00236E60; /* 16 bytes of script variables */
extern s32 D_0023A3A4;

void func_002076E8(void);

/* Clears one of the blocks of script variables. */
void ScriptVarClear(s8 which) {
    s32 i;

    switch (which) {
    case 0:
        for (i = 0; i < 32; i++) {
            D_00236E5C[i] = 0;
        }
        for (i = 0; i < 16; i++) {
            D_00236E60[i] = 0;
        }
        break;
    case 1:
        for (i = 0; i < 32; i++) {
            D_00236E5C[i] = 0;
        }
        break;
    case 2:
        for (i = 0; i < 16; i++) {
            D_00236E60[i] = 0;
        }
        break;
    case 3:
        if (!(D_0023A3A4 & 1)) {
            func_002076E8();
        }
        break;
    }
}

extern u8 *D_00236E24; /* command or character being read */
extern s32 D_00238D58[16];
extern s32 D_00238D98[16];
extern s32 D_0023A3A4;

void ScriptVarClear(s8 which);

void MsgMapReset(void) {
    s32 i;

    if (!(D_0023A3A4 & 1)) {
        ScriptVarClear(0);
    }
    D_00236E24 = (u8 *)0xFFFFFFFF;
    for (i = 0; i < 16; i++) {
        D_00238D58[i] = -1;
        D_00238D98[i] = -1;
    }
}

extern u8 *D_00236E28; /* the script variables */
extern u8 *D_00236E40;
extern u8 *D_00236E44;
extern u8 *D_00236E48;
extern u8 *D_00236E4C;
extern u8 *D_00236E50;
extern u8 *D_00236E54;
extern u8 *D_00236E58;
extern u8 *D_00236E5C;
extern u8 *D_00236E60;
extern u8 *D_0023A358; /* the saved game's state */
extern s8 D_002397FD;
extern s32 D_0023A3A4;

s32 func_00206888(void);
void ScriptVarWrite(u8 width, u16 offset, u32 value);
void MsgSystemReset(void);

/* Points the script's variables into the game state and resets messages. */
void ScriptVarsBind(void) {
    s32 i;

    D_00236E28 = D_0023A358 + 0x424;
    D_00236E44 = D_0023A358 + 0x42A;
    D_00236E5C = D_0023A358 + 0x544;
    D_00236E60 = D_0023A358 + 0x564;
    D_00236E4C = D_0023A358 + 0x524;
    D_00236E40 = D_0023A358 + 0x428;
    D_00236E50 = D_0023A358 + 0x526;
    D_00236E54 = D_0023A358 + 0x528;
    D_00236E58 = D_0023A358 + 0x52A;
    D_00236E48 = D_0023A358 + 0x42B;
    if (D_002397FD == 1 && !(D_0023A3A4 & 0x11)) {
        ScriptVarWrite(1, 8, func_00206888());
    }
    for (i = 0; i < MSG_CHANNELS; i++) {
        gChannels[i].handle = -1;
        gChannels[i].sound = -1;
    }
    MsgSystemReset();
}
