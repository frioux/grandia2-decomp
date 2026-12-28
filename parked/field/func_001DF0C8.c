/* score 915. The centroid is scheduled differently. */
#include "common.h"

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
typedef f32 (*Sqrt)(f32);

s32 func_001DF0C8(f32 *pos, Tri *t, f32 r) {
    Sqrt *sq = (Sqrt *) 0x101994;
    f32 cx;
    f32 cy = (t->a.y + t->b.y) * 0.3333334f;
    f32 cz = (t->b.z + t->a.z) * 0.3333334f;
    f32 x;
    f32 y = (pos[1] - t->p0.y) - cy;
    f32 z;
    f32 d;
    cx = (t->a.x + t->b.x) * 0.3333334f;
    x = (pos[0] - t->p0.x) - cx;
    z = (pos[2] - t->p0.z) - cz;
    d = (*sq)(((x * x) + (y * y)) + (z * z)) - r;
    if (d < (*sq)(((cx * cx) + (cy * cy)) + (cz * cz))) {
        return 1;
    }
    x = t->a.x - cx;
    y = t->a.y - cy;
    z = t->a.z - cz;
    if (d < (*sq)(((x * x) + (y * y)) + (z * z))) {
        return 1;
    }
    x = t->b.x - cx;
    y = t->b.y - cy;
    z = t->b.z - cz;
    if (d < (*sq)(((x * x) + (y * y)) + (z * z))) {
        return 1;
    }
    return 0;
}
