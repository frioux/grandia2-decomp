#include "field_read.h"

extern s32 gFieldReadNextId; /* the next request's id */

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

s32 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32)) {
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
