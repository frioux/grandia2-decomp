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

extern MarkStack00118848 modelNodeHook;
extern s32 modelNodeNumber;

/* Draws a model tree, calling back before nodes the mark stack names. */
void DrawModelTree(Node00118848 *node) {
    if (modelNodeHook.top >= 0 && modelNodeHook.marks[modelNodeHook.top] == ++modelNodeNumber) {
        modelNodeHook.callback(node, modelNodeNumber);
        while (modelNodeHook.marks[--modelNodeHook.top] == modelNodeNumber) {
        }
    }
    (*(void (**)(void))njPushMatrixExSlot)();
    (*(void (**)(s32, Node00118848 *, s32))njCnkMotionTransformXYZSlot)(0, node, 0);
    if (node->model != NULL && !(node->flags & 8)) {
        (*(void (**)(void *))njCnkEasyDrawModelSlot)(node->model);
    }
    if (node->child != NULL) {
        DrawModelTree(node->child);
    }
    njPopMatrixEx();
    if (node->next != NULL) {
        DrawModelTree(node->next);
    }
}
