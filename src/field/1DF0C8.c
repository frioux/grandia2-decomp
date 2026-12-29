#include "common.h"
#include "slots.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct Tri {
    s32 kind;
    Vec3 p0;
    Vec3 a;
    Vec3 b;
} Tri;
/* Whether a sphere touches the one around a triangle. */
s32 MapPolyBoundsTouchSphere(f32 *pos, Tri *t, f32 r) {
    f32 cx, cy, cz;
    f32 x, y, z;
    f32 d;

    cx = t->a.x;
    cy = t->a.y;
    cz = t->a.z;
    x = t->b.x;
    y = t->b.y;
    z = t->b.z;
    cx += x;
    cy += y;
    cz += z;
    cx *= 0.3333334f;
    cy *= 0.3333334f;
    cz *= 0.3333334f;
    x = pos[0];
    y = pos[1];
    z = pos[2];
    x -= t->p0.x;
    y -= t->p0.y;
    z -= t->p0.z;
    x -= cx;
    y -= cy;
    z -= cz;
    d = sqrtf(x * x + y * y + z * z) - r;
    if (d < sqrtf(cx * cx + cy * cy + cz * cz)) {
        return 1;
    }
    x = t->a.x;
    y = t->a.y;
    z = t->a.z;
    x -= cx;
    y -= cy;
    z -= cz;
    if (d < sqrtf(x * x + y * y + z * z)) {
        return 1;
    }
    x = t->b.x;
    y = t->b.y;
    z = t->b.z;
    x -= cx;
    y -= cy;
    z -= cz;
    if (d < sqrtf(x * x + y * y + z * z)) {
        return 1;
    }
    return 0;
}
