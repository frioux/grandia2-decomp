#include "field_read.h"
#include "slots.h"

void FieldReadQueuePush(FieldReadSlot *slot) {
    D_0023A3F8.items[D_0023A3F8.count] = slot;
    D_0023A3F8.count += 1;
}

extern s32 D_0023A3E0;
extern s32 D_0023A3E4;
extern s32 D_0023A3E8;
extern s32 D_0023A3EC;
extern FieldReadSlot *D_002480CC;
extern void FieldFatalError(s32);

void FieldReadUpdate(void) {
    FieldReadSlot **next;
    s32 group;
    s32 id;
    s32 file;
    s32 size;
    s32 data;
    s32 state;

    switch (D_0023A3E0) {
    case 0:
        next = FieldReadQueuePop();
        if (next == 0) {
            break;
        }
        D_002480CC = *next;
        D_0023A3E0++;
    case 1:
        group = D_002480CC->partition;
        id = D_002480CC->file;
        file = afsOpen(group, id);
        if (file == 0) {
            break;
        }
        *(s32 *) D_002480CC->pad4 = file;
        size = (*(s32 (**)(s32))afsGetSectorsSlot)(file);
        D_002480CC->sectors = size;
        if (size == 0) {
            (*(void (**)(s32))afsCloseSlot)(file);
            D_0023A3E0 = 0;
            D_002480CC->state = 2;
            break;
        }
        data = D_002480CC->alloc(size << 11);
        if (data == 0) {
            (*(void (**)(s32))afsCloseSlot)(file);
            D_002480CC->state = 2;
            D_0023A3E0 = 0;
            FieldFatalError(0x15);
            break;
        }
        D_002480CC->buffer = data;
        (*(s32 (**)(s32, s32))afsReadSlot)(file, size);
        D_002480CC->state = 1;
        D_0023A3E0++;
        break;
    case 2:
        file = *(s32 *) D_002480CC->pad4;
        state = (*(s32 (**)(s32))afsGetStateSlot)(file);
        if (state == 4) {
            if (D_0023A3E4 == 0) {
                D_0023A3EC = 30;
                D_0023A3E4 = 1;
                D_0023A3E8++;
            }
            if (D_0023A3EC != 0) {
                D_0023A3EC--;
                break;
            }
            (*(s32 (**)(s32, s32, s32))afsReadSlot)(file, D_002480CC->sectors, D_002480CC->buffer);
            D_0023A3E4 = 0;
        } else if (state == 3) {
            D_0023A3E8 = 0;
            (*(void (**)(s32))afsCloseSlot)(file);
            D_002480CC->state = 2;
            D_0023A3E0 = 0;
        }
        break;
    }
    if (D_0023A3E8 > 20u) {
        func_00250730(1, (group << 16) + id);
    }
}
