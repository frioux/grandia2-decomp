#include "common.h"
#include "battle.h"
#include "slots.h"
#pragma oldas

typedef struct {
    s32 unk0[3];
} Item10AE68;

typedef struct {
    Item10AE68 *items;
    void **order;
    s32 used;
    s32 count;
} List10AE68;

/* Makes room for `count` items and their drawing order. */
void BtlSortListAlloc12(List10AE68 *list, s32 count) {
    s32 order;

    list->items = (Item10AE68 *)memAlloc(count * sizeof(Item10AE68));
    order = memAlloc(count * 4);
    list->count = count;
    list->order = (void **)order;
    list->used = 0;
}
