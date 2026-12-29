/* The handlers' shared maths: interpolating vectors, easing, wrapping angles, part trees and random spread. */
#pragma cc 991111-01
#pragma oldas
#include "common.h"
#include "field_occ.h"
#include "slots.h"

#define COS(x) cosf(x)
#define SIN(x) sinf(x)

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} VuVec3;

/* a node of a model's tree; one of kind 0x1001 has a single child */
typedef struct Node {
    s16 kind;
    u8 pad2[0x2];
    u32 flags;
    struct Node *only;
    u8 padC[0x24];
    struct Node *child;
    struct Node *sibling;
} Node;

f32 OccEase(s32 mode, f32 t);

/* the point of a tween's vector for this frame, counting up forwards and down backwards */
void OccInterpVec(OccEntry *a, VuVec3 *out) {
    OccTween *m = &a->params.tween;
    f32 t;

    if (a->state == OCC_STATE_FORWARD) {
        m->count++;
        if (m->count >= m->time) {
            if (a->flags & OCC_OPTION_3) {
                out->x = m->from[0];
                out->y = m->from[1];
                out->z = m->from[2];
            } else {
                out->x = m->to.f[0];
                out->y = m->to.f[1];
                out->z = m->to.f[2];
            }
            return;
        }
    } else if (a->state == OCC_STATE_BACKWARD) {
        m->count--;
        if (m->count <= 0) {
            out->x = m->from[0];
            out->y = m->from[1];
            out->z = m->from[2];
            return;
        }
    } else {
        return;
    }
    t = OccEase(m->ease - 1, (f32)m->count / (f32)m->time);
    out->x = m->from[0] + m->delta.f[0] * t;
    out->y = m->from[1] + m->delta.f[1] * t;
    out->z = m->from[2] + m->delta.f[2] * t;
}

/* The easing curves of a tween: 1 in and out, 2 in, 3 out. */
f32 OccEase(s32 mode, f32 t) {
    switch (mode) {
    case 0:
        break;
    case 1:
        t = (f32)((double)(-COS((f32)(t * 3.141592)) + 1.0f) * 0.5);
        break;
    case 2:
        t = -COS((f32)(t * 1.570796)) + 1.0f;
        break;
    case 3:
        t = SIN((f32)(t * 1.570796));
        break;
    }
    return t;
}

/* brings three angles in degrees into -180..180 */
void OccWrapDegrees3(f32 *angles) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (angles[i] > 0.0f) {
            while (angles[i] > 180.0f) {
                angles[i] -= 360.0f;
            }
        } else {
            while (angles[i] < -180.0f) {
                angles[i] += 360.0f;
            }
        }
    }
}

/* the same for three angles of 0x10000 to the turn */
void OccWrapAngles3(s32 *angles) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (angles[i] > 0) {
            while (angles[i] > 0x8000) {
                angles[i] -= 0x10000;
            }
        } else {
            while (angles[i] < -0x8000) {
                angles[i] += 0x10000;
            }
        }
    }
}

/* sets (0), clears (1) or toggles (2) flags of a node and all under it */
void OccPartTreeSetFlags(Node *node, u32 flags, s32 operation) {
    Node *child;
    Node *sibling;

    if (node->kind == 0x1001) {
        child = node->only;
        sibling = NULL;
    } else {
        child = node->child;
        sibling = node->sibling;
    }
    switch (operation) {
    case 0:
        node->flags |= flags;
        break;
    case 1:
        node->flags &= ~flags;
        break;
    case 2:
        node->flags ^= flags;
        break;
    default:
        return;
    }
    if (child != NULL) {
        OccPartTreeSetFlags(child, flags, operation);
    }
    if (sibling != NULL) {
        OccPartTreeSetFlags(sibling, flags, operation);
    }
}

/* a random number from -range to range */
f32 OccRandSpread(f32 range) {
    return (((f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f) - 0.5f) * (2.0f * range);
}
