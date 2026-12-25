#include "common.h"

typedef struct Node {
    struct Node *next;
    struct Node *prev;
} Node;

extern Node **D_00BBB308;
extern void func_0029AFB0(char *);

Node *func_002707E8(void) {
    Node **head = D_00BBB308;
    Node *node = *head;

    if (node == 0) {
        func_0029AFB0(STR_003FE1F0);
        while (1) {
        }
    }
    node->prev->next = node->next;
    if (node->next != 0) {
        node->next->prev = node->prev;
    }
    return node;
}
