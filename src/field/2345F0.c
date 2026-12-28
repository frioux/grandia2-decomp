#include "common.h"

typedef struct S2345F0 {
    u16 flags;
    u8 pad2[2];
    s32 state;
    struct S2345F0 *link;
    u8 padC[0x24];
    struct S2345F0 *child;
    struct S2345F0 *next;
    u16 type;
} S2345F0;

extern void func_00234540(S2345F0 *, s32);

void func_002345F0(S2345F0 *node, s32 arg1) {
top:
    if (!(node->flags & 0x1000) && node->type != 6) {
        if (!(node->state & 8)) {
            func_00234540(node->link, arg1);
        }
    } else {
        if (node->state & 8) {
            return;
        }
        node = node->link;
        goto top;
    }
    if (!(node->state & 0x10) && node->child != 0) {
        func_002345F0(node->child, arg1);
    }
    if (node->next != 0) {
        func_002345F0(node->next, arg1);
    }
}
