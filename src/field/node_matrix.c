/*
 * The matrix of one node of a model, found by walking the tree down to it, with
 * or without a motion applied. Alone in its file: it was built with the old
 * assembler, unlike its neighbours.
 */

#include "common.h"
#include "field_node.h"
#include "slots.h"

#pragma oldas

extern s32 gModelMotionType;
extern s32 *gModelMotionData;
extern s8 gModelMotionElements;
extern s32 ModelNodeApplyTransform(FieldNode *, s32, s32 *);

/* the matrix that target is drawn with, under the current one; 0 if it is not in the tree */
s32 FieldNodeGetMatrix(FieldNode *node, FieldNode *target, f32 *matrix) {
    s32 state;
    void (*pop)(void);
retry:
    do {
        state = node->state;
        if (node->flags & FIELD_NODE_BOUNDS) {
            node = (FieldNode *) node->model;
            goto retry;
        }

        njPushMatrixEx();
        if (!(state & FIELD_NODE_NO_TRANSLATE)) {
            MtxTranslateVec(node->pos);
        }
        if (!(state & FIELD_NODE_NO_ROTATE)) {
            MtxRotateVec(node->angle);
        }
        if (!(state & FIELD_NODE_NO_SCALE)) {
            MtxScaleV(node->scale);
        }
        if (node == target) {
            ((void (*)(f32 *)) *(s32 *) njGetMatrixSlot)(matrix);
            pop = *(void (**)(void)) njPopMatrixExSlot;
            pop();
            return 1;
        }
        if (node->child != 0 && FieldNodeGetMatrix(node->child, target, matrix) == 1) {
            pop = *(void (**)(void)) njPopMatrixExSlot;
            pop();
            return 1;
        }
        njPopMatrixEx();
        node = node->next;
    } while (node != 0);
    return 0;
}

/* the same with the motion being played */
s32 FieldNodeGetMotionMatrix(FieldNode *node, FieldNode *target, f32 *matrix) {
    s32 state;
    void (*pop)(void);
retry:
    do {
        if (node->flags & FIELD_NODE_BOUNDS) {
            node = (FieldNode *) node->model;
            goto retry;
        }
        njPushMatrixEx();
        state = node->state;
        if (state & FIELD_NODE_STATIC) {
            if (!(state & FIELD_NODE_NO_TRANSLATE)) {
                MtxTranslateVec(node->pos);
            }
            if (!(state & FIELD_NODE_NO_ROTATE)) {
                MtxRotateVec(node->angle);
            }
            if (!(state & FIELD_NODE_NO_SCALE)) {
                MtxScaleV(node->scale);
            }
        } else {
            ModelNodeApplyTransform(node, gModelMotionType, gModelMotionData);
            njCnkNextMotionNode();
            gModelMotionData += gModelMotionElements * 2;
        }
        if (node == target) {
            ((void (*)(f32 *)) *(s32 *) njGetMatrixSlot)(matrix);
            pop = *(void (**)(void)) njPopMatrixExSlot;
            pop();
            return 1;
        }
        if ((node->child != 0) && (FieldNodeGetMotionMatrix(node->child, target, matrix) == 1)) {
            pop = *(void (**)(void)) njPopMatrixExSlot;
            pop();
            return 1;
        }
        njPopMatrixEx();
        node = node->next;
    } while (node != 0);
    return 0;
}
