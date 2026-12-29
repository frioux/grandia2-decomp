#include "common.h"
#include "slots.h"

typedef struct {
    void *items;
    void *order;
} List0010AF88;

void BtlSortListFree(List0010AF88 *list) {
    memFree(list->items);
    memFree(list->order);
    NO_TAIL_CALL();
}
