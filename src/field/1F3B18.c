#include "common.h"

extern s32 MdlPoolSelect(s32 *);
extern s32 MdlPoolReset();
extern s32 gFldTreasurePool;
typedef struct {
    u8 pad0[2];
    s16 id;
    u8 pad4[0x18];
} Entry;

typedef struct {
    s32 count;
    Entry entries[1];
} Table;

extern Table *gFldTreasureList;

void FldTreasureClear(void) {
    MdlPoolSelect(&gFldTreasurePool);
    MdlPoolReset();
    gFldTreasureList->count = 0;
}

void FldTreasureSetCount(s32 arg0) {
    gFldTreasureList->count = arg0;
}


void *FldTreasureFindById(s16 id) {
    s32 i;

    if (id < 0) {
        return 0;
    }
    for (i = 0; i < gFldTreasureList->count; i++) {
        if (gFldTreasureList->entries[i].id == id) {
            return &gFldTreasureList->entries[i];
        }
    }
    return 0;
}
