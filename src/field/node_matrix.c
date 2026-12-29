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

s32 FieldNodeGetMatrix(FieldNode *node, FieldNode *target, void *arg) {
    s32 state;
    void (*pop)(void);
    retry:
    do {
        state = node->state;
        if (node->flags & FIELD_NODE_BOUNDS) {
            node = (FieldNode *) node->model;
            goto retry;
        }

        (*((void (**)(void)) njPushMatrixExSlot))();
        if (!(state & 1)) {
            MtxTranslateVec(node->pos);
        }
        if (!(state & 2)) {
            MtxRotateVec(node->angle);
        }
        if (!(state & 4)) {
            MtxScaleV(node->scale);
        }
        if (node == target) {
            ((void (*)(void *)) *(s32 *) njGetMatrixSlot)(arg);
            pop = *(void (**)(void)) njPopMatrixExSlot;
            pop();
            return 1;
        }
        if (node->child != 0 && FieldNodeGetMatrix(node->child, target, arg) == 1) {
            pop = *(void (**)(void)) njPopMatrixExSlot;
            pop();
            return 1;
        }
        njPopMatrixEx();
        node = node->next;
    } while (node != 0);
    return 0;
}

s32 FieldNodeGetMotionMatrix(FieldNode *node, FieldNode *target, void *arg) {
    s32 state;
    void (*pop)(void);
retry:
    do {
        if (node->flags & FIELD_NODE_BOUNDS) {
            node = (FieldNode *) node->model;
            goto retry;
        }
        (*((void (**)(void)) njPushMatrixExSlot))();
        state = node->state;
        if (state & 0x40) {
            if (!(state & 1)) {
                MtxTranslateVec(node->pos);
            }
            if (!(state & 2)) {
                MtxRotateVec(node->angle);
            }
            if (!(state & 4)) {
                MtxScaleV(node->scale);
            }
        } else {
            ModelNodeApplyTransform(node, gModelMotionType, gModelMotionData);
            njCnkNextMotionNode();
            gModelMotionData += gModelMotionElements * 2;
        }
        if (node == target) {
            ((void (*)(void *)) *(s32 *) njGetMatrixSlot)(arg);
            pop = *(void (**)(void)) njPopMatrixExSlot;
            pop();
            return 1;
        }
        if ((node->child != 0) && (FieldNodeGetMotionMatrix(node->child, target, arg) == 1)) {
            pop = *(void (**)(void)) njPopMatrixExSlot;
            pop();
            return 1;
        }
        njPopMatrixEx();
        node = node->next;
    } while (node != 0);
    return 0;
}
