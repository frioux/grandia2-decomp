/* score 85. The cross product is loaded and multiplied in another order. */
#include "common.h"

typedef struct Plane {
    s32 unk0;
    f32 p[3];
    f32 a[3];
    f32 b[3];
    f32 n[3];
} Plane;
f32 func_00214870(f32);

s32 func_001DF268(f32 *v, Plane *t, f32 d) {
    f32 x;
    f32 y;
    f32 z;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 s;
    f32 dot;
    x = v[0] - t->p[0];
    y = v[1] - t->p[1];
    z = v[2] - t->p[2];
    ny = (t->a[2] * t->b[0]) - (t->a[0] * t->b[2]);
    nz = (t->b[1] * t->a[0]) - (t->b[0] * t->a[1]);
    nx = (t->a[1] * t->b[2]) - (t->a[2] * t->b[1]);
    s = func_00214870(((nx * nx) + (ny * ny)) + (nz * nz));
    nx *= s;
    ny *= s;
    nz *= s;
    t->n[0] = nx;
    t->n[1] = ny;
    t->n[2] = nz;
    dot = __builtin_fabsf(((x * nx) + (y * ny)) + (z * nz));
    if (d < dot) {
        return 0;
    }
    return 1;
}
