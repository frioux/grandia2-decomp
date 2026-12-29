#include "common.h"

extern s32 *fldModelTable;

s32 FldObjGet(s32 arg0) {
    u8 *new_var; /* matching quirk */
    if (arg0 < 0) {
        return 0;
    }
    if (arg0 < (*fldModelTable)) {
        return *((s32 *) ((new_var = (u8 *) (&fldModelTable[arg0])) + 4));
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

Item *FldObjFindById(s32 id) {
    s32 i;

    for (i = 0; i < ((ItemList *) fldModelTable)->count; i++) {
        Item *item = ((ItemList *) fldModelTable)->items[i];

        if (item->id == id) {
            return item;
        }
    }
    return 0;
}
