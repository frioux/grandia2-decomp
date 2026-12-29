#include "common.h"
#include "field_read.h"
#include "slots.h"

extern short FieldSoftReset();
extern void FieldWaitSecond();
extern s32 FieldSoftResetRequested();

void FieldGdFsOpen(void) {
    gdFsOpen();
}

s32 FieldGdFsCloseRetry(s32 file) {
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

    D_0023A3F4 = table = FieldStaticAlloc32(0x224);
    table->unk0 = 0x10;
    for (i = 0; i < 0x10; i++) {
        D_0023A3F4->slots[i].used = 0;
        D_0023A3F4->slots[i].id = 0;
    }
}

extern FieldReadSlot *D_002480C8;

/* takes the first entry off the queue; the pointer is to a copy of it */
FieldReadSlot **FieldReadQueuePop(void) {
    u16 count = D_0023A3F8.count;
    u8 left = count;
    s32 i;

    if (left == 0) {
        return NULL;
    }
    D_0023A3F8.count = count + 0xFF;
    D_002480C8 = D_0023A3F8.items[0];
    left = count;
    for (i = 0; i < left; i++) {
        D_0023A3F8.items[i] = D_0023A3F8.items[i + 1];
    }
    return &D_002480C8;
}
