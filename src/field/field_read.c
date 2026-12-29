/*
 * Reading from the disc: retrying wrappers for the archive and directory
 * library, and the queue of background reads.
 */

#include "common.h"
#include "slots.h"
#include "field_read.h"
#include "field_heap.h"

#define FIELD_DISC_RETRIES 20

/* asks whether the player pressed the reset buttons, and resets if so */
#define CheckSoftReset() \
    if (FieldSoftResetRequested() == 1) { \
        FieldSoftReset(); \
    }

extern void FieldSoftReset(void);
extern s32 FieldSoftResetRequested(void);
extern s32 FieldWaitSecond(void);
extern void FieldFatalError(s32 code);

/* the read FieldAfsReadStart began, to start again */
extern void *gFieldAfsReadHandle;
extern s32 gFieldAfsReadSectors;
extern void *gFieldAfsReadBuffer;
extern s32 gFieldAfsLoadRetryCount;
extern s32 gFieldAfsErrorCount;

/* the background reads */
extern FieldReadSlot *gFieldReadPopped;
extern FieldReadSlot *gFieldReadCurrent;
extern s32 gFieldReadStep;
extern s32 gFieldReadRetrying;
extern s32 gFieldReadRetryWait;
extern s32 gFieldReadErrorCount;
extern s32 gFieldReadNextId; /* the next request's id */

/* loads an archive's table of `count` files, until it works */
s32 FieldAfsLoadPartitionRetry(s32 partition, char *name, s32 *table, s32 count) {
    for (;;) {
        CheckSoftReset();
        if (afsLoadPartition(partition, name, table, count) == 0) {
            break;
        }
        CheckSoftReset();
        FieldWaitSecond();
        if (++gFieldAfsLoadRetryCount > FIELD_DISC_RETRIES) {
            sysDiscErrorStub(1, partition);
        }
    }
    gFieldAfsLoadRetryCount = 0;
    return 0;
}

/* opens a file of an archive, until it works */
void *FieldAfsOpenRetry(s32 partition, s32 file) {
    for (;;) {
        void *handle = afsOpen(partition, file);

        if (handle != NULL) {
            return handle;
        }
        CheckSoftReset();
        FieldWaitSecond();
    }
}

void FieldAfsReadStart(void *file, s32 sectors, void *buffer) {
    gFieldAfsReadHandle = file;
    gFieldAfsReadSectors = sectors;
    gFieldAfsReadBuffer = buffer;
    (*(s32 (**)(void *, s32, void *))afsReadSlot)(gFieldAfsReadHandle, gFieldAfsReadSectors, gFieldAfsReadBuffer);
}

/* the state of a disc read, restarting it on an error */
s32 FieldAfsGetState(void *file) {
    s32 state;

    if (gFieldAfsErrorCount > FIELD_DISC_RETRIES) {
        sysDiscErrorStub(1, file);
    }
    state = afsGetState(file);
    CheckSoftReset();
    if (state == AFS_STOPPED || state == AFS_ERROR) {
        FieldWaitSecond();
        gFieldAfsErrorCount++;
        afsRead(file, gFieldAfsReadSectors, gFieldAfsReadBuffer);
        return AFS_READING;
    }
    gFieldAfsErrorCount = 0;
    return state;
}

/* reads from a file of the disc's directories, after any other read; 0 when it worked */
s32 FieldGdFsRead(s32 file, s32 sectors, void *buffer) {
    s32 result;

    while (gdFsGetReadingFile() != 0) {
        CheckSoftReset();
    }
    result = (*(s32 (**)(s32, s32, void *))gdFsReadSlot)(file, sectors, buffer);
    if (result != 0) {
        CheckSoftReset();
        return result;
    }
    return 0;
}

void FieldGdFsReqRead(s32 file, s32 sectors, void *buffer) {
    CheckSoftReset();
    (*(s32 (**)(s32, s32, void *))gdFsReqRd32Slot)(file, sectors, buffer);
}

/* passes the name and the directory on, and the handle back */
s32 FieldGdFsOpen(char *name, s32 dir) {
    return (*(s32 (**)(char *, s32)) gdFsOpenSlot)(name, dir);
}

s32 FieldGdFsChangeDirRetry(char *name) {
    for (;;) {
        if (gdFsChangeDir(name) == 0) {
            return 0;
        }
        CheckSoftReset();
        FieldWaitSecond();
    }
}

/* allocates the table of archive reads */
void FieldReadInit(void) {
    FieldReadTable *table;
    s32 i;

    gFieldReadTable = table = FieldStaticAlloc32(sizeof(s32) + FIELD_READ_SLOTS * sizeof(FieldReadSlot) + 0x20);
    table->count = FIELD_READ_SLOTS;
    for (i = 0; i < FIELD_READ_SLOTS; i++) {
        gFieldReadTable->slots[i].used = 0;
        gFieldReadTable->slots[i].id = 0;
    }
}

/* takes the first entry off the queue; the pointer is to a copy of it */
FieldReadSlot **FieldReadQueuePop(void) {
    u16 count = gFieldReadQueue.count;
    u8 left = count;
    s32 i;

    if (left == 0) {
        return NULL;
    }
    gFieldReadQueue.count = count + 0xFF;
    gFieldReadPopped = gFieldReadQueue.items[0];
    left = count;
    for (i = 0; i < left; i++) {
        gFieldReadQueue.items[i] = gFieldReadQueue.items[i + 1];
    }
    return &gFieldReadPopped;
}

void FieldReadQueuePush(FieldReadSlot *slot) {
    gFieldReadQueue.items[gFieldReadQueue.count] = slot;
    gFieldReadQueue.count++;
}

/* works on the background reads, one after another; once a frame */
void FieldReadUpdate(void) {
    FieldReadSlot **next;
    s32 partition;
    s32 id;
    void *file;
    s32 sectors;
    void *buffer;
    s32 state;

    switch (gFieldReadStep) {
    case 0:
        next = FieldReadQueuePop();
        if (next == NULL) {
            break;
        }
        gFieldReadCurrent = *next;
        gFieldReadStep++;
    case 1:
        partition = gFieldReadCurrent->partition;
        id = gFieldReadCurrent->file;
        file = (void *)afsOpen(partition, id);
        if (file == NULL) {
            break;
        }
        gFieldReadCurrent->handle = file;
        sectors = afsGetSectors(file);
        gFieldReadCurrent->sectors = sectors;
        if (sectors == 0) {
            afsClose(file);
            gFieldReadStep = 0;
            gFieldReadCurrent->state = FIELD_READ_DONE;
            break;
        }
        buffer = gFieldReadCurrent->alloc(sectors << SECTOR_SHIFT);
        if (buffer == NULL) {
            afsClose(file);
            gFieldReadCurrent->state = FIELD_READ_DONE;
            gFieldReadStep = 0;
            FieldFatalError(0x15);
            break;
        }
        gFieldReadCurrent->buffer = buffer;
        (*(s32 (**)(void *, s32))afsReadSlot)(file, sectors);
        gFieldReadCurrent->state = FIELD_READ_READING;
        gFieldReadStep++;
        break;
    case 2:
        file = gFieldReadCurrent->handle;
        state = afsGetState(file);
        if (state == AFS_ERROR) {
            if (gFieldReadRetrying == 0) {
                gFieldReadRetryWait = 30;
                gFieldReadRetrying = 1;
                gFieldReadErrorCount++;
            }
            if (gFieldReadRetryWait != 0) {
                gFieldReadRetryWait--;
                break;
            }
            (*(s32 (**)(void *, s32, void *))afsReadSlot)(file, gFieldReadCurrent->sectors, gFieldReadCurrent->buffer);
            gFieldReadRetrying = 0;
        } else if (state == AFS_DONE) {
            gFieldReadErrorCount = 0;
            afsClose(file);
            gFieldReadCurrent->state = FIELD_READ_DONE;
            gFieldReadStep = 0;
        }
        break;
    }
    if (gFieldReadErrorCount > 20u) {
        sysDiscErrorStub(1, (partition << 16) + id);
    }
}

FieldReadSlot *FieldReadSlotNew(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        FieldReadSlot *slot = &gFieldReadTable->slots[i];

        if (slot->used == 0) {
            slot->used = 1;
            return slot;
        }
    }
    return NULL;
}

FieldReadSlot *FieldReadSlotFind(s32 id) {
    s32 i;

    for (i = 0; i < FIELD_READ_SLOTS; i++) {
        FieldReadSlot *slot = &gFieldReadTable->slots[i];

        if (slot->used != 0 && slot->id == id) {
            return slot;
        }
    }
    return NULL;
}

s32 FieldReadFree(s32 id) {
    FieldReadSlotFind(id)->used = 0;
}

s32 FieldReadState(s32 id) {
    FieldReadSlot *slot = FieldReadSlotFind(id);

    if (slot == NULL) {
        return 0;
    } else {
        return slot->state;
    }
}

void *FieldReadData(s32 id) {
    FieldReadSlot *slot = FieldReadSlotFind(id);

    if (slot == NULL) {
        return 0;
    } else {
        return slot->buffer;
    }
}

s32 FieldReadSectors(s32 id) {
    FieldReadSlot *slot = FieldReadSlotFind(id);

    if (slot == NULL) {
        return 0;
    } else {
        return slot->sectors;
    }
}

u8 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32)) {
    FieldReadSlot *slot = FieldReadSlotNew();

    slot->id = gFieldReadNextId++;
    slot->alloc = alloc;
    slot->partition = partition;
    slot->file = file;
    slot->state = 0;
    slot->unk10 = 0;
    slot->sectors = 0;
    slot->used = 1;
    FieldReadQueuePush(slot);
    return slot->id;
}
