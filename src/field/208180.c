#include "field_read.h"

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
