/*
 * Small state the whole field shares: the scratch arena, the field's state and
 * error codes, the script flags and variables, the input lock and the note log.
 */

#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[0x524];
    u8 flags[0x21];
    u8 pad545[0x614 - 0x545];
    s8 vars32[32];
    s8 vars8[8];
} Script;

extern s32 gFieldScratchBase;
extern u32 gFieldScratchTop;
extern u32 gFieldScratchLimit;
extern void FieldFatalError();
extern u16 gMsgState;
extern Script *gSaveData;
extern s32 D_002473FC;
extern s32 gFieldState;
extern s32 gFldInputLock;
extern s32 gNoteLogCount;
extern s32 gFieldError;
extern char **gNoteLogNameTables[];
extern s32 gNoteLogEmptyText;
extern char gNoteLogEntries[][32];
extern s32 gNoteLogHead;

s32 FieldScratchInit(s32 arg0) {
    gFieldScratchBase = arg0;
    gFieldScratchTop = arg0;
    gFieldScratchLimit = arg0 + 0x30000;
    return arg0 + 0x30000;
}

void FieldScratchReset(void) {
    gFieldScratchTop = gFieldScratchBase;
}

u32 FldMemAlloc(u32 arg0) {
    u32 temp_a0;
    u32 temp_a1;
    s32 temp_new;
    temp_a1 = gFieldScratchTop;
    temp_new = ((arg0 >> 2) * 4) + 0x10;
    temp_a0 = temp_a1 + temp_new;
    if (temp_a0 >= ((u32) gFieldScratchLimit)) {
        FieldFatalError(0, temp_a1);
        return 0U;
    }
    gFieldScratchTop = temp_a0;
    return temp_a1;
}

s32 MsgBlocksPlay(void) {
    if (gMsgState == 0xFFFF) {
        return 0;
    }
    return (gMsgState & 0xF000) != 0xE000;
}

s32 MsgNonSystemRunning(void) {
    u16 value = gMsgState;
    s32 kind;

    if (value == 0xFFFF) {
        return 0;
    }
    kind = value & 0xF000;
    if (kind != 0xE000 && kind != 0xF000) {
        return 1;
    }
    return 0;
}

void func_00207548(s32 arg0) {
    D_002473FC = arg0;
}

void FieldSetState(s32 arg0) {
    gFieldState = arg0;
}

s32 FieldGetState(void) {
    return gFieldState;
}

void EvtSystemFlagSet(s32 index, s32 bit, s32 value) {
    if (index >= 0) {
        if (index < 0x21) {
            gSaveData->flags[index] = (gSaveData->flags[index] & ~(1 << bit)) | (value << bit);
        }
    }
}

/* whether a script flag has a value */
s32 ScriptFlagTestBit(s32 index, s32 bit, s32 value) {
    if (index >= 0) {
        if (index < 0x21) {
            u8 flags = gSaveData->flags[index];

            if (value != 0) {
                if ((flags >> bit) & 1) {
                    return 1;
                }
            } else if (!((flags >> bit) & 1)) {
                return 1;
            }
            return 0;
        }
    }
}

/* eight flags for each of 33 entries: set those in mask, and test them */
void ScriptFlagsSet(s32 index, s32 mask, s32 value) {
    if (index < 0) {
        return;
    }
    if (index < 0x21) {
        gSaveData->flags[index] = (gSaveData->flags[index] & ~mask) | value;
    }
}

s32 ScriptFlagsGet(s32 index, s32 mask) {
    if (index >= 0) {
        if (index < 0x21) {
            return gSaveData->flags[index] & mask;
        }
    }
}

void FldInputLockSet(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        gFldInputLock |= 1 << arg0;
        return;
    }
    gFldInputLock = (s32) (gFldInputLock & (~(1 << arg0)));
}

s32 FldInputLockGet(s32 arg0) {
    return (((s32) gFldInputLock) >> arg0) & 1;
}

void ScriptVarArea32Clear(void) {
    s8 *p = gSaveData->vars32;
    s32 i;

    for (i = 31; i >= 0; i--) {
        *p++ = 0;
    }
}

void ScriptVarArea8Clear(void) {
    s8 *p = gSaveData->vars8;
    s32 i;

    for (i = 7; i >= 0; i--) {
        *p++ = 0;
    }
}

s32 NoteLogCountGet(void) {
    return gNoteLogCount;
}

void FieldErrorSet(void) {
    gFieldError = 1;
}

s32 FieldErrorGet(void) {
    return gFieldError;
}

char *NoteLogNameGet(u32 id) {
    u32 table = id >> 16;

    if ((s32)table < 0) {
        return NULL;
    }
    return gNoteLogNameTables[table][id & 0xF];
}

void NoteLogClear(void) {
    s32 *temp_a0;
    s32 *var_s1;
    s32 var_s0;
    var_s1 = &gNoteLogEntries;
    var_s0 = 0x63;
    do {
        temp_a0 = var_s1;
        var_s1 += 8;
        (*((s32 (**)(s32 *, s32 *)) strcpySlot))(temp_a0, &gNoteLogEmptyText);
  do { var_s0 -= 1; } while (0); /* matching quirk */
    }
    while (var_s0 >= 0);
}

void NoteLogAdd(s32 arg0, char *note) {
    char *name;

    gNoteLogCount++;
    name = NoteLogNameGet(arg0);
    if (name == 0) {
        name = STR_00244D60;
    }
    strncpy(gNoteLogEntries[gNoteLogHead], name, 0x1F);
    if (note != 0) {
        strncat(gNoteLogEntries[gNoteLogHead], note, 0x1F);
    }
    gNoteLogHead++;
    if (gNoteLogHead >= 100) {
        gNoteLogHead = 0;
    }
}

/* the last `count` notes of the log, newest first */
void NoteLogGet(s32 count, char **out) {
    s32 index = gNoteLogHead;
    s32 i;

    index--;
    if (index < 0) {
        index = 99;
    }
    for (i = 0; i < count; i++) {
        out[i] = gNoteLogEntries[index];
        index--;
        if (index < 0) {
            index = 99;
        }
    }
}
