#include "common.h"

typedef struct Node0010D7D8 {
    s32 flags;
    s32 unk4;
    u8 pad8[0x24];
    struct Node0010D7D8 *child;
    struct Node0010D7D8 *next;
} Node0010D7D8;

typedef struct {
    s32 index;
    s32 last;
} Range0010D7D8;

extern void ModelTreeToggleHidden(Node0010D7D8 *);

void ModelTreeToggleNth(Range0010D7D8 *range, Node0010D7D8 *node) {
  next:
    if (range->index == range->last) {
        if (node->unk4 != 0) {
            node->flags ^= 8;
        }
        if (node->child != 0) {
            ModelTreeToggleHidden(node->child);
        }
    }
    if (++range->index > range->last) {
        return;
    }
    if (node->child != 0) {
        ModelTreeToggleNth(range, node->child);
    }
    if (range->index > range->last) {
        return;
    }
    if (node->next != 0) {
        node = node->next;
        goto next;
    }
}
