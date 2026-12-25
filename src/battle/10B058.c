#include "common.h"

typedef struct {
    void *items;
    void *keys;
    void *order;
} List0010B058;

void func_0010B058(List0010B058 *list) {
    (*(void (**)(void *))0x101798)(list->items);
    (*(void (**)(void *))0x101798)(list->keys);
    (*(void (**)(void *))0x101798)(list->order);
    NO_TAIL_CALL();
}
