#include "common.h"

typedef struct Node0011BAC0 {
    s32 flags;
    s32 unk4;
    u8 pad8[0x24];
    struct Node0011BAC0 *child;
    struct Node0011BAC0 *next;
} Node0011BAC0;

typedef struct {
    s32 index;
    s32 last;
    Node0011BAC0 *found;
} Range0011BAC0;

extern void func_0011BB70(Range0011BAC0 *, Node0011BAC0 *);
extern void func_0011BD10(Range0011BAC0 *, Node0011BAC0 *);

void func_0011BAC0(Range0011BAC0 *range, Node0011BAC0 *node) {
  next:
    if (range->index == range->last) {
        func_0011BB70(range, node);
        if (node->child != 0) {
            func_0011BD10(range, node->child);
        }
    }
    if (++range->index > range->last) {
        return;
    }
    if (node->child != 0) {
        func_0011BAC0(range, node->child);
    }
    if (range->index > range->last) {
        return;
    }
    if (node->next != 0) {
        node = node->next;
        goto next;
    }
}
