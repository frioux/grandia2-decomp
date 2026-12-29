#include "field_read.h"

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
