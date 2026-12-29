#include "common.h"

typedef struct {
    u8 pad0[0x32];
    u16 unk32;
} S20B708_arg0;

void ChrObjSetFlagsParty(S20B708_arg0 *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        arg0->unk32 = (u16) ((arg0->unk32) | arg1);
        return;
    }
    arg0->unk32 = (u16) ((arg0->unk32) & (~arg1));
}

typedef struct {
    u8 pad0[0x38];
    u16 unk38;
} S20B730_arg0;

void ChrObjSetFlags2Party(S20B730_arg0 *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        arg0->unk38 = (u16) ((arg0->unk38) | arg1);
        return;
    }
    arg0->unk38 = (u16) ((arg0->unk38) & (~arg1));
}

typedef struct {
    u8 pad0[2];
    s16 id;
    u8 pad4[0x30];
} SlotData;

typedef struct {
    s32 used;
    SlotData data;
} Slot;

typedef struct {
    s32 count;
    Slot slots[1];
} SlotList;

extern SlotList *gFieldPartyModels;

void *FieldPartyShownAlloc(void) {
    s32 i;

    for (i = 0; i < gFieldPartyModels->count; i++) {
        if (gFieldPartyModels->slots[i].used == 0) {
            gFieldPartyModels->slots[i].used = 1;
            return &gFieldPartyModels->slots[i].data;
        }
    }
    return 0;
}

s32 FieldPartyShownFree(s32 id) {
    SlotList *list = gFieldPartyModels;
    s32 i;
    s32 count;

    count = list->count;
    for (i = 0; i < count; i++) {
        if (list->slots[i].data.id == id) {
            list->slots[i].used = 0;
            return 1;
        }
    }
    return 0;
}
