#include "common.h"
#include "field_node.h"
#pragma oldas

extern s32 D_0023AF58;
extern s32 D_0023AF54;
extern s8 D_0023AF4C;
extern s32 func_002177A0(FieldNode *, s32, s32);

s32 FieldNodeGetMotionMatrix(FieldNode *node, FieldNode *target, void *arg) {
    s32 state;
    void (*pop)(void);
retry:
    do {
        if (node->flags & FIELD_NODE_BOUNDS) {
            node = node->u.link;
            goto retry;
        }
        (*((void (**)(void)) 0x10087C))();
        state = node->state;
        if (state & 0x40) {
            if (!(state & 1)) {
                FieldNodeTranslate(node->pos);
            }
            if (!(state & 2)) {
                FieldNodeRotate(node->angle);
            }
            if (!(state & 4)) {
                FieldNodeScale(node->scale);
            }
        } else {
            func_002177A0(node, D_0023AF58, D_0023AF54);
            (*((void (**)(void)) 0x100974))();
            D_0023AF54 += D_0023AF4C * 8;
        }
        if (node == target) {
            ((void (*)(void *)) *(s32 *) 0x1006C0)(arg);
            pop = *(void (**)(void)) 0x10080C;
            pop();
            return 1;
        }
        if ((node->child != 0) && (FieldNodeGetMotionMatrix(node->child, target, arg) == 1)) {
            pop = *(void (**)(void)) 0x10080C;
            pop();
            return 1;
        }
        (*((void (**)(void)) 0x10080C))();
        node = node->next;
    } while (node != 0);
    return 0;
}
