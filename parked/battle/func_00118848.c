/* Parked: score 335 (levers). */
#include "common.h"
#include "slots.h"

typedef struct Node00118848 {
    s32 flags;
    void *model;
    u8 pad8[0x24];
    struct Node00118848 *child;
    struct Node00118848 *next;
} Node00118848;

typedef struct {
    s32 top;
    void (*callback)(Node00118848 *, s32);
    s32 marks[1];
} MarkStack00118848;

extern MarkStack00118848 D_00164ED0;
extern s32 D_0016CC90;

void DrawModelTree(Node00118848 *node) {
    Node00118848 *other;
    while (other != 0) {
        if ((D_00164ED0.top >= 0) && (D_00164ED0.marks[D_00164ED0.top] == (++D_0016CC90))) {
            D_00164ED0.callback(node, D_0016CC90);
            while (D_00164ED0.marks[--D_00164ED0.top] == D_0016CC90) {
            }
        }
        (*((void (**)(void)) njPushMatrixExSlot))();
        (*((void (**)(s32, Node00118848 *, s32)) njCnkMotionTransformXYZSlot))(0, node, 0);
        if ((node->model != 0) && (!(node->flags & 8))) {
            (*((void (**)(void *)) njCnkEasyDrawModelSlot))(node->model);
        }
        if (node->child != 0) {
            DrawModelTree(node->child);
        }
        njPopMatrixEx();
        other = node->next;
        node = other;
    }
}
