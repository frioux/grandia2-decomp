#include "common.h"
/* On its own: built without the first scheduling pass, unlike its neighbours. */
#pragma nosched

typedef struct Node10D898 {
    s32 flags;
    s32 enabled;
    u8 pad8[0x24];
    struct Node10D898 *child;
    struct Node10D898 *next;
} Node10D898;

void ModelTreeToggleHidden(Node10D898 *node) {
    Node10D898 *other;

    do {
        if (node->enabled != 0) {
            node->flags ^= 8;
        }
        other = node->child;
        if (other != 0) {
            ModelTreeToggleHidden(other);
        }
        other = node->next;
        node = other;
    } while (other != 0);
}
