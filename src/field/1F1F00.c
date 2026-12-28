#include "common.h"
#pragma cc 991111-01

typedef struct VuVec3 {
    f32 x;
    f32 y;
    f32 z;
} VuVec3;

#include "field_occ.h"

struct VuVec3;
struct OccCond;
struct OccEntry;
struct VuVec3;
f32 OccEase(s32, f32);
void OccInterpVec(struct OccEntry *, struct VuVec3 *);
void OccInterpVec(OccEntry *a, VuVec3 *out) {
    OccTween *m = (( OccTween *)((u8 *)(a) + 0x20));
    f32 t;

    if (a->state == 4) {
        m->count++;
        if (m->count >= m->time) {
            if (a->flags & 0x400) {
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
    } else if (a->state == 6) {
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

#define COS(x) (*(f32 (**)(f32))0x10192C)(x)
#define SIN(x) (*(f32 (**)(f32))0x101978)(x)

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
