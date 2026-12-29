#include "common.h"
#include "slots.h"

typedef struct {
    void *items;
    void *keys;
    void *order;
} List0010B058;

void BtlKeyListFree12(List0010B058 *list) {
    memFree(list->items);
    memFree(list->keys);
    memFree(list->order);
    NO_TAIL_CALL();
}
