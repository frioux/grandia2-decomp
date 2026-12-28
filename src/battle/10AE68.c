#include "common.h"
#include "battle.h"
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
void func_0010AE68(List10AE68 *list, s32 count) {
    s32 order;

    list->items = (Item10AE68 *)(*(s32 (**)(s32))0x1017A8)(count * sizeof(Item10AE68));
    order = (*(s32 (**)(s32))0x1017A8)(count * 4);
    list->count = count;
    list->order = (void **)order;
    list->used = 0;
}
