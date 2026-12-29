/* score 55 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct S21C850 {
    s16 type;
    u8 pad2[6];
    struct S21C850 *link;
    u8 padC[0x24];
    struct S21C850 *child;
    struct S21C850 *next;
} S21C850;
typedef struct  {
    u8 pad0[0x2C];
    S21C850 *root;
} S21C850Obj;
extern S21C850 *D_002494B0[];

S21C850 *func_0021C850(S21C850Obj *obj, s32 index) {
    S21C850 *node = obj->root;
    s32 depth = 0;
    s32 i;
    if (node == 0) {
        return 0;
    }
    for (i = 0; i < index; i++) {
        if (node->type == 0x1001) {
            node = node->link;
        }
        if (node->child != 0) {
            D_002494B0[depth++] = node;
            node = node->child;
        } else {
            while ((node->next == 0) && (depth > 0)) {
                node = D_002494B0[--depth];
                node->child++;
                node->child--;
            }
            if (node->next == 0) {
                return 0;
            }
            node = node->next;
        }
    }
    if (node->type == 0x1001) {
        return node->link;
    }
    return node;
}
