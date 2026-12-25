#include "common.h"

typedef struct Node0010DB10 {
    u8 pad0[0x2C];
    struct Node0010DB10 *child;
    struct Node0010DB10 *next;
} Node0010DB10;

Node0010DB10 *func_0010DB10(Node0010DB10 *node, s32 *count) {
    Node0010DB10 *found;

    if (--*count < 0) {
        return node;
    }
    if (node->child != 0) {
        found = func_0010DB10(node->child, count);
    }
    if (*count >= 0 && node->next != 0) {
        found = func_0010DB10(node->next, count);
    }
    return found;
}
