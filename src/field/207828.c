#include "common.h"
#include "slots.h"

extern s32 gNoteLogCount;
extern s32 gNoteLogHead;
extern char gNoteLogEntries[][32];
extern char *NoteLogNameGet(s32);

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

extern s32 gFieldAfsLoadRetryCount;
extern void FieldSoftReset(void);
extern s32 FieldWaitSecond(void);
extern s32 FieldSoftResetRequested(void);

s32 FieldAfsLoadPartitionRetry(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    for (;;) {
        if (FieldSoftResetRequested() == 1) {
            FieldSoftReset();
        }
        if (afsLoadPartition(arg0, arg1, arg2, arg3) == 0) {
            break;
        }
        if (FieldSoftResetRequested() == 1) {
            FieldSoftReset();
        }
        FieldWaitSecond();
        if (++gFieldAfsLoadRetryCount >= 0x15) {
            sysDiscErrorStub(1, arg0);
        }
    }
    gFieldAfsLoadRetryCount = 0;
    return 0;
}
