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

extern MarkStack001189D8 modelNodeHook;
extern s32 modelNodeNumber;

/* DrawModelTree for multi-texture models. */
void DrawModelTreeMulti(Node001189D8 *node) {
    if (modelNodeHook.top >= 0 && modelNodeHook.marks[modelNodeHook.top] == ++modelNodeNumber) {
        modelNodeHook.callback(node, modelNodeNumber + 0x1000);
        while (modelNodeHook.marks[--modelNodeHook.top] == modelNodeNumber) {
        }
    }
    (*(void (**)(void))njPushMatrixExSlot)();
    (*(void (**)(s32, Node001189D8 *, s32))njCnkMotionTransformXYZSlot)(0, node, 0);
    if (node->model != NULL && !(node->flags & 8)) {
        (*(void (**)(void *))njCnkEasyMultiDrawModelSlot)(node->model);
    }
    if (node->child != NULL) {
        DrawModelTreeMulti(node->child);
    }
    njPopMatrixEx();
    if (node->next != NULL) {
        DrawModelTreeMulti(node->next);
    }
}
