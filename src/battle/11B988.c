#include "common.h"

typedef struct Node0011B988 {
    s32 flags;
    s32 unk4;
    u8 pad8[0x24];
    struct Node0011B988 *child;
    struct Node0011B988 *next;
} Node0011B988;

typedef struct {
    s32 index;
    s32 last;
    Node0011B988 *found;
} Range0011B988;



void ModelTreeFindNode(Range0011B988 *range, Node0011B988 *node) {
  next:
    if (range->index == range->last) {
        if (node->unk4 != 0) {
            range->found = node;
        }
    }
    if (++range->index > range->last) {
        return;
    }
    if (node->child != 0) {
        ModelTreeFindNode(range, node->child);
    }
    if (range->index > range->last) {
        return;
    }
    if (node->next != 0) {
        node = node->next;
        goto next;
    }
}
