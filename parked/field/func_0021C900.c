/* score 120 - 1 instructions more than the disc, so the shape of the code differs */
#include "common.h"

typedef struct S21C850 {
    s16 type;
    u8 pad2[6];
    struct S21C850 *link;
    u8 padC[0x24];
    struct S21C850 *child;
    struct S21C850 *next;
    u8 pad38[2];
    s16 flags;
} S21C850;

typedef struct {
    u8 pad0[0x2C];
    S21C850 *root;
} S21C850Obj;

extern S21C850 *D_002494B0[];

void func_0021C900(S21C850Obj *obj, s32 on) {
    S21C850 *node = obj->root;
    s32 depth;

    if (node == 0) {
        return;
    }
    on &= 1;
    depth = 0;
    while (1) {
        if (node->type == 0x1001) {
            node = node->link;
        }
        if (on) {
            node->flags |= 1;
        } else {
            node->flags &= ~1;
        }
        if (node->child != 0) {
            D_002494B0[depth++] = node;
            node = node->child;
            continue;
        }
        while (node->next == 0 && depth > 0) {
            node = D_002494B0[--depth];
        }
        node = node->next;
        if (node == 0) {
            break;
        }
    }
}
