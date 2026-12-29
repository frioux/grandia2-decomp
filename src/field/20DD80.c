#include "common.h"

extern s32 *evtAreaTable;

s32 FldObjGet(s32 arg0) {
    u8 *new_var; /* matching quirk */
    if (arg0 < 0) {
        return 0;
    }
    if (arg0 < (*evtAreaTable)) {
        return *((s32 *) ((new_var = (u8 *) (&evtAreaTable[arg0])) + 4));
    }
    return 0;
}

typedef struct {
    u8 pad0[2];
    s16 id;
} Item;

typedef struct {
    s32 count;
    Item *items[1];
} ItemList;

Item *func_0020DDB8(s32 id) {
    s32 i;

    for (i = 0; i < ((ItemList *) evtAreaTable)->count; i++) {
        Item *item = ((ItemList *) evtAreaTable)->items[i];

        if (item->id == id) {
            return item;
        }
    }
    return 0;
}
