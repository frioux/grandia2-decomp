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

extern SlotList *D_0023A8EC;
extern Fixed D_002484F8[];

void *PartyGetMemberById(s32 id) {
    s32 i;

    if (id <= 0) {
        return 0;
    }
    if (id >= 10) {
        return 0;
    }
    if (id >= 8) {
        return &D_002484F8[id];
    }
    for (i = 0; i < D_0023A8EC->count; i++) {
        if (D_0023A8EC->slots[i].used != 0 && D_0023A8EC->slots[i].id == id) {
            return &D_0023A8EC->slots[i].pad4;
        }
    }
    return 0;
}
