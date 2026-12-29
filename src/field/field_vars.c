/*
 * Small state the whole field shares: the scratch arena, the field's state and
 * error codes, the script flags and variables, the input lock and the note log.
 */

#include "common.h"
#include "field_msg.h"
#include "field_save.h"
#include "slots.h"

#define FIELD_SCRATCH_SIZE 0x30000
#define SYSTEM_FLAG_BYTES 0x21 /* one more than there are */
#define NOTE_LOG_LINES 100
#define NOTE_LOG_WIDTH 32

extern u8 *gFieldScratchBase;
extern u8 *gFieldScratchTop;
extern u8 *gFieldScratchLimit;
extern void FieldFatalError();
extern s32 D_002473FC;
extern s32 gFieldState;
extern s32 gFldInputLock; /* a bit for each reason */
extern s32 gFieldError;
extern char **gNoteLogNameTables[];
extern char gNoteLogEntries[NOTE_LOG_LINES][NOTE_LOG_WIDTH];
extern s32 gNoteLogCount;
extern s32 gNoteLogHead;

/* takes over a block for the allocations that last as long as the map */
u8 *FieldScratchInit(u8 *block) {
    gFieldScratchBase = block;
    gFieldScratchTop = block;
    gFieldScratchLimit = block + FIELD_SCRATCH_SIZE;
    return block + FIELD_SCRATCH_SIZE;
}

void FieldScratchReset(void) {
    gFieldScratchTop = gFieldScratchBase;
}

/* allocates from that block: whole words, and 16 bytes over */
/* allocates from that block: whole words, and 16 bytes over */
void *FldMemAlloc(u32 size) {
    u8 *block = gFieldScratchTop;
    u32 bytes = size / 4 * 4 + 16;
    u8 *top = block + bytes;

    if (top >= gFieldScratchLimit) {
        FieldFatalError(0, block);
        return NULL;
    }
    gFieldScratchTop = top;
    return block;
}

/* whether a message is running that the game waits for */
s32 MsgBlocksPlay(void) {
    if (gMsgState.id == MSG_NONE) {
        return 0;
    }
    return (gMsgState.id & 0xF000) != 0xE000;
}

/* the same, leaving out messages 0xF000 and up too */
s32 MsgNonSystemRunning(void) {
    u16 id = gMsgState.id;
    s32 kind;

    if (id == MSG_NONE) {
        return 0;
    }
    kind = id & 0xF000;
    if (kind != 0xE000 && kind != 0xF000) {
        return 1;
    }
    return 0;
}

/* sets a word that nothing reads; nothing calls it */
void func_00207548(s32 value) {
    D_002473FC = value;
}

void FieldSetState(s32 state) {
    gFieldState = state;
}

s32 FieldGetState(void) {
    return gFieldState;
}

/* sets a system flag by its byte and bit; script flag 0x800 is byte 0, bit 7 */
void EvtSystemFlagSet(s32 index, s32 bit, s32 value) {
    if (index < 0) {
        return;
    }
    if (index < SYSTEM_FLAG_BYTES) {
        gSaveData->systemFlags[index] = (gSaveData->systemFlags[index] & ~(1 << bit)) | (value << bit);
    }
}

/* whether a system flag has a value */
s32 ScriptFlagTestBit(s32 index, s32 bit, s32 value) {
    if (index >= 0) {
        if (index < SYSTEM_FLAG_BYTES) {
            u8 flags = gSaveData->systemFlags[index];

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

/* replaces the bits in mask of a byte of system flags */
void ScriptFlagsSet(s32 index, s32 mask, s32 value) {
    if (index < 0) {
        return;
    }
    if (index < SYSTEM_FLAG_BYTES) {
        gSaveData->systemFlags[index] = (gSaveData->systemFlags[index] & ~mask) | value;
    }
}

s32 ScriptFlagsGet(s32 index, s32 mask) {
    if (index >= 0) {
        if (index < SYSTEM_FLAG_BYTES) {
            return gSaveData->systemFlags[index] & mask;
        }
    }
}

void FldInputLockSet(s32 reason, s32 on) {
    if (on != 0) {
        gFldInputLock |= 1 << reason;
        return;
    }
    gFldInputLock &= ~(1 << reason);
}

s32 FldInputLockGet(s32 reason) {
    return (gFldInputLock >> reason) & 1;
}

void ScriptVarArea32Clear(void) {
    s8 *p = gSaveData->varArea32;
    s32 i;

    for (i = 31; i >= 0; i--) {
        *p++ = 0;
    }
}

void ScriptVarArea8Clear(void) {
    s8 *p = gSaveData->varArea8;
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

/* the name of an id: a table in the upper half, an entry in the lower */
char *NoteLogNameGet(u32 id) {
    u32 table = id >> 16;

    if ((s32)table < 0) {
        return NULL;
    }
    return gNoteLogNameTables[table][id & 0xF];
}

void NoteLogClear(void) {
    s32 i;

    for (i = 0; i < NOTE_LOG_LINES; i++) {
        (*(s32 (**)(char *, char *))strcpySlot)(gNoteLogEntries[i], STR_00244D58);
    }
}

/* adds a line: the name of what it is about, and a text after it */
void NoteLogAdd(s32 id, char *note) {
    char *name;

    gNoteLogCount++;
    name = NoteLogNameGet(id);
    if (name == 0) {
        name = STR_00244D60;
    }
    strncpy(gNoteLogEntries[gNoteLogHead], name, NOTE_LOG_WIDTH - 1);
    if (note != 0) {
        strncat(gNoteLogEntries[gNoteLogHead], note, NOTE_LOG_WIDTH - 1);
    }
    gNoteLogHead++;
    if (gNoteLogHead >= NOTE_LOG_LINES) {
        gNoteLogHead = 0;
    }
}

/* the last `count` notes of the log, newest first */
void NoteLogGet(s32 count, char **out) {
    s32 index = gNoteLogHead;
    s32 i;

    index--;
    if (index < 0) {
        index = NOTE_LOG_LINES - 1;
    }
    for (i = 0; i < count; i++) {
        out[i] = gNoteLogEntries[index];
        index--;
        if (index < 0) {
            index = NOTE_LOG_LINES - 1;
        }
    }
}
