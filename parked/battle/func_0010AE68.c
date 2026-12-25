#include "common.h"
#include "battle.h"

typedef struct {
    s32 unk0[3];
} Item10AE68;

typedef struct {
    Item10AE68 *items;
    void **order;
    s32 used;
    s32 count;
} List10AE68;

void func_0010AE68(List10AE68 *list, s32 count) {
    list->items = mAlloc(count * sizeof(Item10AE68));
    list->order = mAlloc(count * 4);
    list->count = count;
    list->used = 0;
}
