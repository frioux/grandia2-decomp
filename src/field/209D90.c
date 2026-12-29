#include "common.h"

typedef struct ModelNode {
    u8 pad0[0x30];
    struct ModelNode *child;
    struct ModelNode *next;
} ModelNode;

typedef struct {
    u8 pad0[0x2C];
    ModelNode *root;
} Model;

extern ModelNode *gModelNodeStack[];

/* the node at `index` of the tree, counted depth first */
ModelNode *ModelNodeByIndex(Model *model, s32 index) {
    ModelNode *node = model->root;
    s32 i = 0;
    s32 depth = 0;

    do { /* matching quirk */
        if (index == 0xFF) {
            return NULL;
        }
        while (1) {
            if (i == index) {
                return node;
            }
            if (node->child != NULL) {
                depth++;
                depth--; /* matching quirk */
                gModelNodeStack[depth++] = node;
                node = node->child;
                i++;
            } else {
                while (node->next == NULL && depth > 0) {
                    node = gModelNodeStack[--depth];
                }
                if (node->next == NULL) {
                    return NULL;
                }
                node = node->next;
                i++;
            }
        }
    } while (0);
}
