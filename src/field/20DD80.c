#include "common.h"

extern s32 *D_00239ED4;

s32 func_0020DD80(s32 arg0) {
    u8 *new_var; /* matching quirk */
    if (arg0 < 0) {
        return 0;
    }
    if (arg0 < (*D_00239ED4)) {
        return *((s32 *) ((new_var = (u8 *) (&D_00239ED4[arg0])) + 4));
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

    for (i = 0; i < ((ItemList *) D_00239ED4)->count; i++) {
        Item *item = ((ItemList *) D_00239ED4)->items[i];

        if (item->id == id) {
            return item;
        }
    }
    return 0;
}
