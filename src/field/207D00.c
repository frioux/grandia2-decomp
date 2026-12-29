#include "common.h"
#include "field_read.h"
#include "slots.h"

extern short FieldSoftReset();
extern void FieldWaitSecond();
extern s32 FieldSoftResetRequested();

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

extern FieldReadTable *FieldStaticAlloc32(s32);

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

extern FieldReadSlot *gFieldReadPopped;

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
