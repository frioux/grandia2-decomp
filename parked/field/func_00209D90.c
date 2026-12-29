/* score 520 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct S209D90Node {
    u8 pad0[0x30];
    struct S209D90Node *child;
    struct S209D90Node *next;
} S209D90Node;
typedef struct  {
    u8 pad0[0x2C];
    S209D90Node *root;
} S209D90;
extern S209D90Node *D_2480E0[];

S209D90Node *ModelNodeByIndex(S209D90 *arg0, s32 arg1) {
    S209D90Node *node = arg0->root;
    s32 i = 0;
    s32 depth = 0;
    if (arg1 == 0xFF) {
        return 0;
    }
    for (;;) {
        if (i == arg1) {
            return node;
        }
        do {
        }
        while (0);
        if (node->child != 0) {
            D_2480E0[depth++] = node;
            i++;
            node = node->child;
        } else {
            node = node->next;
            while ((node == 0) && (depth > 0)) {
                node = D_2480E0[--depth]->next;
            }
            i = 0;
            if (node == i) {
                return 0;
            }
        }
    }
}
