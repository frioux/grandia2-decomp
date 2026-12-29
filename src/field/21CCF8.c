#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    s32 unk0;
    s32 unk4;
    Vec center;
    f32 radius;
} ModelBound;

typedef struct ModelNode {
    s32 unk0;
    s32 state;
    ModelBound *bound;
    Vec position;
    Vec angle;
    Vec scale;
    struct ModelNode *child;
    struct ModelNode *next;
} ModelNode;

extern void MtxTranslateVec(Vec *);
extern void MtxRotateVec(Vec *);
extern void MtxScaleV(Vec *);
extern void MtxTransformFull(Vec4 *, Vec4 *);
extern void SphereEncloseClip(Vec4 *, f32 *, Vec4 *, f32);

void ModelCalcBounds(ModelNode *node, Vec4 *center, f32 *radius) {
    Vec4 childCenter;
    Vec4 p;
    f32 childRadius;
    f32 r;
    s32 state;
    f32 one = 1.0f;

    *radius = 0.0f;
    r = childRadius = *radius;
    njPushMatrixEx();
    center->x = r;
    center->y = r;
    center->z = r;
    *radius = r;
    do {
        njUnitMatrix(0);
        state = node->state;
        if (!(state & 1)) {
            MtxTranslateVec(&node->position);
        }
        if (!(state & 2)) {
            MtxRotateVec(&node->angle);
        }
        if (!(state & 4)) {
            MtxScaleV(&node->scale);
        }
        if (node->child != NULL) {
            ModelCalcBounds(node->child, &childCenter, &childRadius);
            childCenter.w = one;
            MtxTransformFull(&childCenter, &childCenter);
            SphereEncloseClip(center, radius, &childCenter, childRadius);
        }
        if (node->bound != NULL) {
            p.x = node->bound->center.x;
            p.y = node->bound->center.y;
            p.z = node->bound->center.z;
            p.w = one;
            r = node->bound->radius;
            MtxTransformFull(&p, &p);
        } else {
            p.x = 0.0f;
            p.y = 0.0f;
            p.z = 0.0f;
            p.w = one;
            r = p.x;
        }
        SphereEncloseClip(center, radius, &p, r);
        node = node->next;
    } while (node != NULL);
    njPopMatrixEx();
}
