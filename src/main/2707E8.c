#include "common.h"

/* The GS memory allocator: blocks of GS memory in a doubly linked list, and a
   list of the unused list entries. */
typedef struct Node {
    struct Node *next;
    struct Node *prev;
    s32 addr; /* in units of 64 words */
    s32 size;
    s32 frames;
} Node;

extern Node D_00BB8B08[];
extern Node *D_00BBB308; /* head of the unused entries */
extern Node *D_00BBB30C; /* head of the block list */
extern Node *D_00BBB310;
extern Node *D_00BBB314;
extern s32 D_00BBB318; /* free units */
extern void printf(char *);

Node *func_002707E8(void) {
    Node *head = D_00BBB308;
    Node *node = head->next;

    if (node == 0) {
        printf(STR_003FE1F0);
        while (1) {
        }
    }
    node->prev->next = node->next;
    if (node->next != 0) {
        node->next->prev = node->prev;
    }
    return node;
}

void func_00270858(void) {
    Node *n;
    s32 i;

    D_00BBB318 = 0x1440;
    D_00BBB30C = D_00BB8B08;
    D_00BBB310 = D_00BBB314 = D_00BB8B08 + 1;
    D_00BBB308 = D_00BB8B08 + 2;
    for (i = 3; i < 511; i++) {
        D_00BB8B08[i].next = &D_00BB8B08[i + 1];
        D_00BB8B08[i].prev = &D_00BB8B08[i - 1];
        D_00BB8B08[i].size = 0;
    }
    D_00BB8B08[0].next = 0;
    D_00BB8B08[2].next = &D_00BB8B08[3];
    D_00BB8B08[511].prev = &D_00BB8B08[510];
    D_00BB8B08[2].size = 0;
    D_00BB8B08[511].next = 0;
    D_00BB8B08[2].prev = 0;
    D_00BB8B08[1].next = 0;
    D_00BB8B08[1].prev = 0;
    D_00BB8B08[0].prev = 0;
    n = func_002707E8();
    n->size = 0x1440;
    n->addr = 0x2BC0;
    n->prev = D_00BBB30C;
    n->next = D_00BBB30C->next;
    D_00BBB30C->next = n;
    if (n->next != 0) {
        n->next->prev = n;
    }
}
