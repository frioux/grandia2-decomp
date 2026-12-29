#include "common.h"

typedef struct Area1C {
    u8 pad0[0x1C];
} Area1C;

typedef struct Area1CTable {
    s32 count;
    Area1C areas[1];
} Area1CTable;

extern Area1CTable *gFldTreasureList;

/* The area of an index, or nothing when there is none. */
Area1C *FldTreasureGet(s16 id) {
    s32 n = id;

    if (id < 0) {
        return 0;
    }
    if (id >= gFldTreasureList->count) {
        return 0;
    }
    return &gFldTreasureList->areas[n];
}
