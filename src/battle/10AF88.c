#include "common.h"

typedef struct {
    void *items;
    void *order;
} List0010AF88;

void func_0010AF88(List0010AF88 *list) {
    (*(void (**)(void *))0x101798)(list->items);
    (*(void (**)(void *))0x101798)(list->order);
    NO_TAIL_CALL();
}
