#include "common.h"
#pragma nosched

typedef struct Node11BD10 {
    u8 pad0[0x2C];
    struct Node11BD10 *child;
    struct Node11BD10 *next;
} Node11BD10;

extern void UnitHiddenNodeSet(s32, Node11BD10 *);

void ModelTreeApplyAll(s32 arg0, Node11BD10 *node) {
    Node11BD10 *other;

    do {
        UnitHiddenNodeSet(arg0, node);
        other = node->child;
        if (other != 0) {
            ModelTreeApplyAll(arg0, other);
        }
        other = node->next;
        node = other;
    } while (other != 0);
}
