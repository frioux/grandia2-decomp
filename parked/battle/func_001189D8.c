/* Parked: score 335 (levers). */
#include "common.h"
#include "slots.h"

typedef struct Node001189D8 {
    s32 flags;
    void *model;
    u8 pad8[0x24];
    struct Node001189D8 *child;
    struct Node001189D8 *next;
} Node001189D8;

typedef struct {
    s32 top;
    void (*callback)(Node001189D8 *, s32);
    s32 marks[1];
} MarkStack001189D8;

extern MarkStack001189D8 D_00164ED0;
extern s32 D_0016CC90;

void DrawModelTreeMulti(Node001189D8 *node) {
    Node001189D8 *other;
    while (other != 0) {
        if ((D_00164ED0.top >= 0) && (D_00164ED0.marks[D_00164ED0.top] == (++D_0016CC90))) {
            D_00164ED0.callback(node, D_0016CC90 + 0x1000);
            while (D_00164ED0.marks[--D_00164ED0.top] == D_0016CC90) {
            }
        }
        (*((void (**)(void)) njPushMatrixExSlot))();
        (*((void (**)(s32, Node001189D8 *, s32)) njCnkMotionTransformXYZSlot))(0, node, 0);
        if ((node->model != 0) && (!(node->flags & 8))) {
            (*((void (**)(void *)) njCnkEasyMultiDrawModelSlot))(node->model);
        }
        if (node->child != 0) {
            DrawModelTreeMulti(node->child);
        }
        njPopMatrixEx();
        other = node->next;
        node = other;
    }
}
