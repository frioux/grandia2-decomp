#include "common.h"
#include "battle.h"

typedef struct {
    s32 unk0[3];
} Item10AFD0;

typedef struct {
    Item10AFD0 *items;
    void **keys;
    void **order;
    s32 count;
} List10AFD0;

void BtlKeyListAlloc12(List10AFD0 *list, s32 count) {
    list->items = mAlloc(count * sizeof(Item10AFD0));
    list->keys = mAlloc(count * 4);
    list->order = mAlloc(count * 4);
    list->count = count;
}
