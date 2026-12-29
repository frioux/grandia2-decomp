#include "common.h"
#include "field_node.h"
#include "slots.h"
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

        (*((void (**)(void)) njPushMatrixExSlot))();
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
            ((void (*)(void *)) *(s32 *) njGetMatrixSlot)(arg);
            pop = *(void (**)(void)) njPopMatrixExSlot;
            pop();
            return 1;
        }
        if (node->child != 0 && FieldNodeGetMatrix(node->child, target, arg) == 1) {
            pop = *(void (**)(void)) njPopMatrixExSlot;
            pop();
            return 1;
        }
        njPopMatrixEx();
        node = node->next;
    } while (node != 0);
    return 0;
}
