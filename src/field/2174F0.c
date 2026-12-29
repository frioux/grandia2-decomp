#include "common.h"
#include "field_node.h"
#include "slots.h"

extern s32 (*gFieldNodeCullFuncs[2])(f32 *, f32);
extern u8 gFieldNodeScaleDepth;
extern s8 gFieldNodeCullEnabled;
extern u16 gFieldNodeDrawMode;
extern FieldNode *gFieldNodeCurrent;
extern f32 gFieldNodeScrollU;
extern f32 gFieldNodeScrollV;
extern void FieldNodeDrawCulled(FieldNode *);
extern void func_002148B0(u8 *);
extern void ModelUvScroll(s16 *, f32, f32);
extern void ModelDrawChunks(FieldNodeModel *);

void FieldNodeDraw(FieldNode *node) {
    FieldNodeModel *model;
    s32 skip;
    s32 pushed;
    do {
        if (node->flags & FIELD_NODE_BOUNDS) {
            FieldNodeDrawCulled(node);
            break;
        }
        func_002148B0((u8 *) node->pos + 4);
        pushed = 0;
        gFieldNodeCurrent = node;
        njPushMatrixEx();
        skip = node->state;
        gFieldNodeDrawMode = node->command;
        if (!(skip & 1)) {
            MtxTranslateVec(node->pos);
        }
        if (!(skip & 2)) {
            MtxRotateVec(node->angle);
        }
        if (!(skip & 4)) {
            gFieldNodeScaleDepth++;
            pushed = 1;
            MtxScaleV(node->scale);
        }
        {
            f32 u = node->scrollU;
            f32 v = node->scrollV;
            gFieldNodeScrollU = u;
            gFieldNodeScrollV = v;
        }
        if (((u16) gFieldNodeDrawMode) & 0x80) {
            if (node->u.model != 0 && node->u.model->keys != 0) {
                ModelUvScroll(node->u.model->keys, gFieldNodeScrollU, gFieldNodeScrollV);
            }
        }
        model = node->u.model;
        do {
            if ((!(skip & 8)) && (model != 0)) {
                if (((model->radius == 0.0f) || (gFieldNodeCullEnabled == 0)) || (gFieldNodeCullFuncs[gFieldNodeScaleDepth & 1](model->centre, model->radius) != 0)) {
                    s32 command = (s16) gFieldNodeDrawMode;
                    if (((command == 0x2A) || (command == 0x3A)) || (command == 0x22)) {
                        njControl3D(0x40200000);
                        ModelDrawChunks(model);
                        njControl3D(0x40200000);
                    } else {
                        ModelDrawChunks(model);
                    }
                }
            }
        }
        while (0);      /* matching quirk */
        do {
        }
        while (0);      /* matching quirk */
        if ((!(skip & 0x10)) && (node->child != 0)) {
            FieldNodeDraw(node->child);
        }
        gFieldNodeScaleDepth -= pushed;
        (*((s32 (**)(void)) njPopMatrixExSlot))();
        node = node->next;
    }
    while (node != 0);
}
