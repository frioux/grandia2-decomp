#include "common.h"
#include "field_node.h"
#pragma oldas


s32 FieldNodeGetMatrix(FieldNode *node, FieldNode *target, void *arg) {
    s32 state;
    void (*pop)(void);
    retry:
    do {
        state = node->state;
        if (node->flags & FIELD_NODE_BOUNDS) {
            node = node->u.link;
            goto retry;
        }

        (*((void (**)(void)) 0x10087C))();
        if (!(state & 1)) {
            FieldNodeTranslate(node->pos);
        }
        if (!(state & 2)) {
            FieldNodeRotate(node->angle);
        }
        if (!(state & 4)) {
            FieldNodeScale(node->scale);
        }
        if (node == target) {
            ((void (*)(void *)) *(s32 *) 0x1006C0)(arg);
            pop = *(void (**)(void)) 0x10080C;
            pop();
            return 1;
        }
        if (node->child != 0 && FieldNodeGetMatrix(node->child, target, arg) == 1) {
            pop = *(void (**)(void)) 0x10080C;
            pop();
            return 1;
        }
        (*((void (**)(void)) 0x10080C))();
        node = node->next;
    } while (node != 0);
    return 0;
}
