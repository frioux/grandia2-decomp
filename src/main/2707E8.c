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

extern Node gsMemNodes[];
extern Node *gsMemSpareList; /* head of the unused entries */
extern Node *gsMemList; /* head of the block list */
extern Node *gsMemListHead;
extern Node *gsMemListTail;
extern s32 gsMemFreeUnits; /* free units */
extern void printf(char *);

Node *gsMemNodeGet(void) {
    Node *head = gsMemSpareList;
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

void gsMemInit(void) {
    Node *n;
    s32 i;

    gsMemFreeUnits = 0x1440;
    gsMemList = gsMemNodes;
    gsMemListHead = gsMemListTail = gsMemNodes + 1;
    gsMemSpareList = gsMemNodes + 2;
    for (i = 3; i < 511; i++) {
        gsMemNodes[i].next = &gsMemNodes[i + 1];
        gsMemNodes[i].prev = &gsMemNodes[i - 1];
        gsMemNodes[i].size = 0;
    }
    gsMemNodes[0].next = 0;
    gsMemNodes[2].next = &gsMemNodes[3];
    gsMemNodes[511].prev = &gsMemNodes[510];
    gsMemNodes[2].size = 0;
    gsMemNodes[511].next = 0;
    gsMemNodes[2].prev = 0;
    gsMemNodes[1].next = 0;
    gsMemNodes[1].prev = 0;
    gsMemNodes[0].prev = 0;
    n = gsMemNodeGet();
    n->size = 0x1440;
    n->addr = 0x2BC0;
    n->prev = gsMemList;
    n->next = gsMemList->next;
    gsMemList->next = n;
    if (n->next != 0) {
        n->next->prev = n;
    }
}
