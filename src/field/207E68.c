#include "field_read.h"
#include "slots.h"

void FieldReadQueuePush(FieldReadSlot *slot) {
    gFieldReadQueue.items[gFieldReadQueue.count] = slot;
    gFieldReadQueue.count += 1;
}

extern s32 gFieldReadStep;
extern s32 gFieldReadRetrying;
extern s32 gFieldReadErrorCount;
extern s32 gFieldReadRetryWait;
extern FieldReadSlot *gFieldReadCurrent;
extern void FieldFatalError(s32);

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
