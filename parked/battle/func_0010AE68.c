/* Parked: score 65, the mflo of the size is not moved into the delay slot the same way. */
#include "common.h"
#pragma oldas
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
    list->items = ((void *(**)()) 0x1017A8)[0](count * (sizeof(Item10AE68)));
    list->order = ((void *(**)(s32)) 0x1017A8)[0](count * 4);
    list->count = count;
    list->used = 0;
}
