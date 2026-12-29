#include "common.h"

typedef struct {
    s16 id;
} Item;

typedef struct {
    s16 count;
    Item *items[1];
} ItemList;

Item *SndCueListFind(ItemList *list, s32 id) {
    s32 i;

    for (i = 0; i < list->count; i++) {
        if (list->items[i]->id == id) {
            return list->items[i];
        }
    }
    return NULL;
}
