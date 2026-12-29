#include "common.h"

typedef struct ModelNode {
    s16 type;
    u8 pad2[6];
    struct ModelNode *link;
    u8 padC[0x24];
    struct ModelNode *child;
    struct ModelNode *next;
} ModelNode;

typedef struct {
    u8 pad0[0x2C];
    ModelNode *root;
} ChrModel;

extern ModelNode *gModelWalkStack[];

/* the node at `index` of the tree, counted depth first; one that only links to another counts as that */
ModelNode *ChrModelGetPartByIndex(ChrModel *model, s32 index) {
    ModelNode *node = model->root;
    s32 depth = 0;
    s32 i;

    if (node == NULL)
        return NULL;
    for (i = 0; i < index;) {
        if (node->type == 0x1001)
            node = node->link;
        if (node->child != NULL) {
            gModelWalkStack[depth++] = node;
            node = node->child;
            i++;
        } else {
            if (node->next != NULL) {
                node = node->next;
                i++;
            } else {
                while (node->next == NULL && depth > 0)
                    node = gModelWalkStack[--depth];
                if (node->next == NULL)
                    return NULL;
                node = node->next;
                i++;
            }
        }
    }
    if (node->type == 0x1001)
        return node->link;
    return node;
}
