#include "common.h"

typedef struct {
    u8 pad0[0x44];
} ModelNode;

typedef struct {
    u16 id;
    u16 node;
} ModelPart;

typedef struct {
    u8 pad0[0x2C];
    ModelNode *nodes;
    u8 pad30[0x38];
    ModelPart *parts;
} ChrModel;

/* the node of the part with this id; the list ends with id 0 */
ModelNode *ChrModelFindPart(ChrModel *model, s32 id) {
    ModelPart *parts = model->parts;
    s32 i;

    if (parts == NULL)
        return NULL;
    for (i = 0;; i++) {
        s32 o = i * 4;
        if (*(u16 *) ((u8 *) parts + o) == id)
            return &model->nodes[*(u16 *) ((u8 *) parts - -o + 2)]; /* matching quirk */
        if (*(u16 *) ((u8 *) parts + o) == 0)
            return NULL;
    }
}
