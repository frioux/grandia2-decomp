#include "common.h"
#include "battle.h"

typedef struct {
    s32 unk0[2];
} Item10B0B0;

typedef struct {
    Item10B0B0 *items;
    void **keys;
    void **order;
    s32 count;
} List10B0B0;

void BtlKeyListAlloc8(List10B0B0 *list, s32 count) {
    list->items = mAlloc(count * sizeof(Item10B0B0));
    list->keys = mAlloc(count * 4);
    list->order = mAlloc(count * 4);
    list->count = count;
}
