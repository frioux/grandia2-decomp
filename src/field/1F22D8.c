#include "common.h"

typedef struct Node {
    s16 kind;
    u8 pad2[2];
    u32 flags;
    struct Node *only;
    u8 padC[0x24];
    struct Node *child;
    struct Node *sibling;
} Node;

/* sets (0), clears (1) or toggles (2) flags of a node and all under it */
void OccPartTreeSetFlags(Node *node, u32 flags, s32 operation) {
    Node *child;
    Node *sibling;

    if (node->kind == 0x1001) {
        child = node->only;
        sibling = NULL;
    } else {
        child = node->child;
        sibling = node->sibling;
    }
    switch (operation) {
    case 0:
        node->flags |= flags;
        break;
    case 1:
        node->flags &= ~flags;
        break;
    case 2:
        node->flags ^= flags;
        break;
    default:
        return;
    }
    if (child != NULL) {
        OccPartTreeSetFlags(child, flags, operation);
    }
    if (sibling != NULL) {
        OccPartTreeSetFlags(sibling, flags, operation);
    }
}
