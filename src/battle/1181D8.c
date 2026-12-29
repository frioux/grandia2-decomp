#include "common.h"
/* On its own: built without the first scheduling pass, unlike its neighbours. */
#pragma nosched

typedef struct Node1181D8 {
    u8 pad0[0x2C];
    struct Node1181D8 *child;
    struct Node1181D8 *next;
} Node1181D8;

void ModelTreeCountNodes(Node1181D8 *node, s32 *count) {
    Node1181D8 *other;
    do {
        other = node->child;
        (*count)++;
        if (other != 0) {
            ModelTreeCountNodes(other, count);
        }
        do {
            other = node->next;
        } while (0);
        node = other;
    }
    while (other != 0);
}
