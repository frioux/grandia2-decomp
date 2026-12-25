#include "field_read.h"

extern s32 D_0023A3F0; /* the next request's id */
extern FieldReadSlot *func_00208180();
extern FieldReadSlot *func_00208140(void);
extern void func_00207E68(FieldReadSlot *slot);

void FieldReadFree(void) {
    func_00208180()->used = 0;
}

s32 FieldReadState(s32 id) {
    FieldReadSlot *slot = func_00208180(id);

    if (slot == NULL) {
        return 0;
    } else {
        return slot->state;
    }
}

void *FieldReadData(s32 id) {
    FieldReadSlot *slot = func_00208180(id);

    if (slot == NULL) {
        return 0;
    } else {
        return slot->buffer;
    }
}

s32 FieldReadSectors(s32 id) {
    FieldReadSlot *slot = func_00208180(id);

    if (slot == NULL) {
        return 0;
    } else {
        return slot->sectors;
    }
}

s32 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32)) {
    FieldReadSlot *slot = func_00208140();

    slot->id = D_0023A3F0++;
    slot->alloc = alloc;
    slot->partition = partition;
    slot->file = file;
    slot->state = 0;
    slot->unk10 = 0;
    slot->sectors = 0;
    slot->used = 1;
    func_00207E68(slot);
    return slot->id;
}
