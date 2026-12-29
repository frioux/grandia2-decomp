#include "common.h"

typedef struct {
    s32 used;
    u8 pad4[2];
    s16 id;
    u8 pad8[0x30];
} Slot;

typedef struct {
    s32 count;
    Slot slots[1];
} SlotList;

typedef struct {
    u8 data[0x34];
} Fixed;

extern SlotList *gFieldPartyModels;
extern Fixed gFieldPartyExtraMembers[];

void *PartyGetMemberById(s32 id) {
    s32 i;

    if (id <= 0) {
        return 0;
    }
    if (id >= 10) {
        return 0;
    }
    if (id >= 8) {
        return &gFieldPartyExtraMembers[id];
    }
    for (i = 0; i < gFieldPartyModels->count; i++) {
        if (gFieldPartyModels->slots[i].used != 0 && gFieldPartyModels->slots[i].id == id) {
            return &gFieldPartyModels->slots[i].pad4;
        }
    }
    return 0;
}
