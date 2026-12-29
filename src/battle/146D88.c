#include "common.h"

typedef struct Node {
    u32 flags;
    void *model;
    u8 unk8[0x24];
    struct Node *child;
    struct Node *sibling;
} Node;

void ModelTreeShowAll(Node *node) {
    if (node->model != 0) {
        node->flags &= ~8;
    }
    if (node->child != 0) {
        ModelTreeShowAll(node->child);
    }
    if (node->sibling != 0) {
        ModelTreeShowAll(node->sibling);
    }
}
