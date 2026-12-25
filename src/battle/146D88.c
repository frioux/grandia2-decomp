#include "common.h"

typedef struct Node {
    u32 flags;
    void *model;
    u8 unk8[0x24];
    struct Node *child;
    struct Node *sibling;
} Node;

void func_00146D88(Node *node) {
    if (node->model != 0) {
        node->flags &= ~8;
    }
    if (node->child != 0) {
        func_00146D88(node->child);
    }
    if (node->sibling != 0) {
        func_00146D88(node->sibling);
    }
}
