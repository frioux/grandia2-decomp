#include "common.h"

typedef struct {
    void *items;
    void *order;
} List0010AED8;

void func_0010AED8(List0010AED8 *list) {
    (*(void (**)(void *))0x101798)(list->items);
    (*(void (**)(void *))0x101798)(list->order);
    NO_TAIL_CALL();
}
