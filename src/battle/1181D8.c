#include "common.h"
#pragma nosched

typedef struct Node1181D8 {
    u8 pad0[0x2C];
    struct Node1181D8 *child;
    struct Node1181D8 *next;
} Node1181D8;

void func_001181D8(Node1181D8 *node, s32 *count) {
    Node1181D8 *other;
    do {
        other = node->child;
        (*count)++;
        if (other != 0) {
            func_001181D8(other, count);
        }
        do {
            other = node->next;
        } while (0);
        node = other;
    }
    while (other != 0);
}
