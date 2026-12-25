#include "common.h"
#pragma nosched

typedef struct Node11BD10 {
    u8 pad0[0x2C];
    struct Node11BD10 *child;
    struct Node11BD10 *next;
} Node11BD10;

extern void func_0011BB70(s32, Node11BD10 *);

void func_0011BD10(s32 arg0, Node11BD10 *node) {
    Node11BD10 *other;

    do {
        func_0011BB70(arg0, node);
        other = node->child;
        if (other != 0) {
            func_0011BD10(arg0, other);
        }
        other = node->next;
        node = other;
    } while (other != 0);
}
