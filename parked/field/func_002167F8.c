#include "common.h"

typedef struct S2167F8 {
    s32 unk0;
    s32 flags;
    u8 pad8[0x28];
    struct S2167F8 *child;
    struct S2167F8 *next;
} S2167F8;

void func_002167F8(S2167F8 *node) {
    do {
        node->flags |= 0xC0;
        if (node->child != 0) {
            func_002167F8(node->child);
        }
        node = node->next;
    } while (node != 0);
}
