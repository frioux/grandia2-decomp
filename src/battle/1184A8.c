#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[8];
    f32 position[3];
    f32 radius;
} Hit001184A8;

typedef struct Node001184A8 {
    s32 flags;
    Hit001184A8 *hit;
    u8 pad8[0x24];
    struct Node001184A8 *child;
    struct Node001184A8 *next;
} Node001184A8;

f32 *ModelTreeCalcSpheres(Node001184A8 *node, f32 *out) {
    f32 origin[3];

    (*(void (**)(void))njPushMatrixExSlot)();
    (*(void (**)(s32, Node001184A8 *, s32))njCnkMotionTransformXYZSlot)(0, node, 0);
    if (node->hit != 0) {
        njCalcPoint(0, node->hit->position, out);
        out += 3;
        if (node->flags & 8) {
            *out = 0.0f;
        } else {
            *out = node->hit->radius;
        }
    } else {
        origin[0] = origin[1] = origin[2] = 0.0f;
        njCalcPoint(0, origin, out);
        out += 3;
        *out = 0.0f;
    }
    out++;
    if (node->child != 0) {
        out = ModelTreeCalcSpheres(node->child, out);
    }
    njPopMatrixEx();
    if (node->next != 0) {
        out = ModelTreeCalcSpheres(node->next, out);
    }
    return out;
}
