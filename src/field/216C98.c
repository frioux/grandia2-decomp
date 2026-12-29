#include "common.h"

typedef struct {
    u8 pad0[0x44];
} ModelNode;

typedef struct {
    u16 id;
    u16 node;
} ModelPart;

typedef struct {
    ModelPart entries[1];
} ModelPartList;

typedef struct {
    u8 pad0[0x2C];
    ModelNode *nodes;
    u8 pad30[0x38];
    ModelPartList *parts;
} ChrModel;

/* the node of the part with this id; the list ends with id 0 */
ModelNode *ChrModelFindPart(ChrModel *model, s32 id) {
    ModelPartList *parts = model->parts;
    s32 i;

    if (parts == NULL) {
        return NULL;
    }
    for (i = 0;; i++) {
        if (parts->entries[i].id == id) {
            return &model->nodes[parts->entries[i].node];
        }
        if (parts->entries[i].id == 0) {
            return NULL;
        }
    }
}
