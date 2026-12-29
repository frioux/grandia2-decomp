#include "common.h"
#include "slots.h"


typedef struct Node {
    u32 flags;
    s32 model;
    f32 position[3];
    s32 angle[3];
    f32 scale[3];
    struct Node *child;
    struct Node *sibling;
} Node;

extern s32 EnvLightPickForBoxGa(s32 i);

/* Draws a chain of model nodes, choosing the draw routine for each. */
void EnvStageDrawSiblings(Node *node, s32 i) {
    (*(void (**)(void))njPushMatrixExSlot)();
    njTranslate(0, node->position[0], node->position[1], node->position[2]);
    njRotateXYZ(0, node->angle[0], node->angle[1], node->angle[2]);
    njScale(0, node->scale[0], node->scale[1], node->scale[2]);
    if (EnvLightPickForBoxGa(i) == 0) {
        njCnkEasyDrawModel(node->model);
    } else {
        njCnkGaMultiDrawModel(node->model);
    }
    njPopMatrixEx();
    if (node->sibling != 0) {
        EnvStageDrawSiblings(node->sibling, i + 16);
    }
}

/* Draws a tree of model nodes, by one of two draw routines. */
void EnvStageDrawTree(s32 other, Node *node) {
    (*(void (**)(void))njPushMatrixExSlot)();
    njTranslate(0, node->position[0], node->position[1], node->position[2]);
    njRotateXYZ(0, node->angle[0], node->angle[1], node->angle[2]);
    njScale(0, node->scale[0], node->scale[1], node->scale[2]);
    if (node->model != 0 && !(node->flags & 8)) {
        if (other == 0) {
            njCnkEasyDrawModel(node->model);
        } else {
            njCnkGaMultiDrawModel(node->model);
        }
    }
    if (node->child != 0) {
        EnvStageDrawTree(other, node->child);
    }
    njPopMatrixEx();
    if (node->sibling != 0) {
        EnvStageDrawTree(other, node->sibling);
    }
}

typedef struct {
    u8 pad0[0x14];
    f32 x;                  /* +0x14 */
    u8 pad18[4];
    f32 z;                  /* +0x1C */
    f32 toX;                /* +0x20 */
    f32 toY;
    f32 toZ;                /* +0x28 */
} View0012B768;

typedef struct {
    s32 angle;
    s32 spread;             /* +0x4 */
    s32 height;             /* +0x8 */
    u8 area[0x20];
} Range0012B768;

extern View0012B768 btlCameraShot;
extern s32 EnvLightSelectForZoneGa(void *, s32);
extern void EnvStageDrawTree(s32, Node *);

/* Draws the parts of the stage that the camera can see. */
void EnvStageDrawVisible(Node *part, Range0012B768 *range) {
    s32 angle;
    s32 lit;
    s32 distance;
    s32 rise;

    angle = ((s32)(atan2f(btlCameraShot.toX, btlCameraShot.toZ) * 65536.0 / 6.283184) - range->angle) & 0xFFFF;
    if (angle <= range->spread) {
        distance = (s32)(atan2f(njSqrt(btlCameraShot.toX * btlCameraShot.toX + btlCameraShot.toZ * btlCameraShot.toZ), btlCameraShot.toY) * 65536.0 / 6.283184);
        if (distance >= range->height) {
            rise = (s32)(atan2f(btlCameraShot.toX - btlCameraShot.x, btlCameraShot.toZ - btlCameraShot.z) * 65536.0 / 6.283184);
            if (((rise - (range->angle + range->spread / 2) + 0x2800) & 0xFFFF) <= 0x5000) {
                goto next;
            }
        }
    }
    lit = EnvLightSelectForZoneGa(range, 0);
    (*(void (**)(void))njPushMatrixExSlot)();
    njTranslate(0, part->position[0], part->position[1], part->position[2]);
    njRotateXYZ(0, part->angle[0], part->angle[1], part->angle[2]);
    njScale(0, part->scale[0], part->scale[1], part->scale[2]);
    if (part->model != NULL && !(part->flags & 8)) {
        if (lit == 0) {
            njCnkEasyDrawModel(part->model);
        } else {
            njCnkGaMultiDrawModel(part->model);
        }
    }
    if (part->child != 0) {
        EnvStageDrawTree(lit, part->child);
    }
    njPopMatrixEx();
next:
    if (part->sibling != NULL) {
        EnvStageDrawVisible(part->sibling, range + 1);
    }
}
