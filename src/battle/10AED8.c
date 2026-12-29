#include "common.h"
#include "slots.h"

typedef struct {
    void *items;
    void *order;
} List0010AED8;

void BtlSortListFree12(List0010AED8 *list) {
    memFree(list->items);
    memFree(list->order);
    NO_TAIL_CALL();
}
