/*
 * Reading from the disc: retrying wrappers for the archive and directory
 * library, and the queue of background reads.
 */

#include "common.h"
#include "slots.h"
#include "field_read.h"

extern s32 gFieldAfsLoadRetryCount;
extern void FieldSoftReset(void);
extern s32 FieldWaitSecond(void);
extern s32 FieldSoftResetRequested(void);
extern s32 gFieldAfsReadHandle;
extern s32 gFieldAfsReadBuffer;
extern s32 gFieldAfsReadSectors;
extern s32 gFieldAfsErrorCount;
extern FieldReadTable *FieldStaticAlloc32(s32);
extern FieldReadSlot *gFieldReadPopped;
extern s32 gFieldReadStep;
extern s32 gFieldReadRetrying;
extern s32 gFieldReadErrorCount;
extern s32 gFieldReadRetryWait;
extern FieldReadSlot *gFieldReadCurrent;
extern void FieldFatalError(s32);
extern s32 gFieldReadNextId; /* the next request's id */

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

void FieldAfsOpenRetry(s32 partition, s32 file) {
    s32 one = 1;

retry:                      /* matching quirk: a loop statement is compiled differently */
    if (afsOpen(partition, file) == 0) {
        if (FieldSoftResetRequested() == one) {
            FieldSoftReset();
        }
        FieldWaitSecond();
        goto retry;
    }
}

void FieldAfsReadStart(s32 a, s32 b, s32 c) {
    gFieldAfsReadHandle = a;
    gFieldAfsReadSectors = b;
    gFieldAfsReadBuffer = c;
    (*(s32 (**)(s32, s32, s32))afsReadSlot)(gFieldAfsReadHandle, gFieldAfsReadSectors, gFieldAfsReadBuffer);
}

/* the state of a disc read, restarting it on an error */
s32 FieldAfsGetState(s32 file) {
    s32 state;

    if (gFieldAfsErrorCount >= 0x15) {
        sysDiscErrorStub(1, file);
    }
    state = (*(s32 (**)(s32)) afsGetStateSlot)(file);
    if (FieldSoftResetRequested() == 1) {
        FieldSoftReset();
    }
    if (state == 1 || state == 4) {
        FieldWaitSecond();
        gFieldAfsErrorCount++;
        (*(void (**)(s32, s32, s32)) afsReadSlot)(file, gFieldAfsReadSectors, gFieldAfsReadBuffer);
        return 2;
    }
    gFieldAfsErrorCount = 0;
    return state;
}

s32 FieldGdFsRead(s32 a, s32 b, s32 c) {
    s32 result;

    while (gdFsGetReadingFile() != 0) {
        if (FieldSoftResetRequested() == 1) {
            FieldSoftReset();
        }
    }
    result = gdFsRead(a, b, c);
    if (result != 0) {
        if (FieldSoftResetRequested() == 1) {
            FieldSoftReset();
        }
        return result;
    }
    return 0;
}

void FieldGdFsReqRead(s32 arg0, s32 arg1, s32 arg2) {
    if (FieldSoftResetRequested() == 1) {
        FieldSoftReset();
    }
    (*(s32 (**)(s32, s32, s32))gdFsReqRd32Slot)(arg0, arg1, arg2);
}

void FieldGdFsOpen(void) {
    gdFsOpen();
}

s32 FieldGdFsChangeDirRetry(s32 file) {
    s32 one = 1;

retry:                      /* matching quirk: a loop statement is compiled differently */
    if ((*(s32 (**)(s32)) gdFsChangeDirSlot)(file) != 0) {
        if (FieldSoftResetRequested() == one) {
            FieldSoftReset();
        }
        FieldWaitSecond();
        goto retry;
    }
    return 0;
}

/* allocates the table of archive reads */
void FieldReadInit(void) {
    FieldReadTable *table;
    s32 i;

    gFieldReadTable = table = FieldStaticAlloc32(0x224);
    table->unk0 = 0x10;
    for (i = 0; i < 0x10; i++) {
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
    gFieldReadQueue.count += 1;
}

void FieldReadUpdate(void) {
    FieldReadSlot **next;
    s32 group;
    s32 id;
    s32 file;
    s32 size;
    s32 data;
    s32 state;

    switch (gFieldReadStep) {
    case 0:
        next = FieldReadQueuePop();
        if (next == 0) {
            break;
        }
        gFieldReadCurrent = *next;
        gFieldReadStep++;
    case 1:
        group = gFieldReadCurrent->partition;
        id = gFieldReadCurrent->file;
        file = afsOpen(group, id);
        if (file == 0) {
            break;
        }
        *(s32 *) gFieldReadCurrent->pad4 = file;
        size = (*(s32 (**)(s32))afsGetSectorsSlot)(file);
        gFieldReadCurrent->sectors = size;
        if (size == 0) {
            (*(void (**)(s32))afsCloseSlot)(file);
            gFieldReadStep = 0;
            gFieldReadCurrent->state = 2;
            break;
        }
        data = gFieldReadCurrent->alloc(size << 11);
        if (data == 0) {
            (*(void (**)(s32))afsCloseSlot)(file);
            gFieldReadCurrent->state = 2;
            gFieldReadStep = 0;
            FieldFatalError(0x15);
            break;
        }
        gFieldReadCurrent->buffer = data;
        (*(s32 (**)(s32, s32))afsReadSlot)(file, size);
        gFieldReadCurrent->state = 1;
        gFieldReadStep++;
        break;
    case 2:
        file = *(s32 *) gFieldReadCurrent->pad4;
        state = (*(s32 (**)(s32))afsGetStateSlot)(file);
        if (state == 4) {
            if (gFieldReadRetrying == 0) {
                gFieldReadRetryWait = 30;
                gFieldReadRetrying = 1;
                gFieldReadErrorCount++;
            }
            if (gFieldReadRetryWait != 0) {
                gFieldReadRetryWait--;
                break;
            }
            (*(s32 (**)(s32, s32, s32))afsReadSlot)(file, gFieldReadCurrent->sectors, gFieldReadCurrent->buffer);
            gFieldReadRetrying = 0;
        } else if (state == 3) {
            gFieldReadErrorCount = 0;
            (*(void (**)(s32))afsCloseSlot)(file);
            gFieldReadCurrent->state = 2;
            gFieldReadStep = 0;
        }
        break;
    }
    if (gFieldReadErrorCount > 20u) {
        sysDiscErrorStub(1, (group << 16) + id);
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

    for (i = 0; i < 16; i++) {
        FieldReadSlot *slot = &gFieldReadTable->slots[i];

        if (slot->used != 0 && slot->id == id) {
            return slot;
        }
    }
    return NULL;
}

void FieldReadFree(s32 id) {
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
