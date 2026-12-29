#include "common.h"

typedef f32 FVECTOR[4];
typedef struct VuVec3 {
    f32 x;
    f32 y;
    f32 z;
} VuVec3;
typedef struct MapPolyTri {
    FVECTOR v0;
    f32 e1[3];
    FVECTOR e2;
    FVECTOR normal;
    s32 kind;
    u8 pad44[0xC];
} MapPolyTri;

f32 MapPolyNearestVertexHeight(VuVec3 *a, MapPolyTri *p) {
    f32 dx;
    f32 dz;
    f32 y;
    f32 vy;
    f32 d;
    f32 best;
    f32 t;
    f32 x;
    f32 z;
    f32 h;
    dx = a->x - p->v0[0x1];
    dz = a->z - p->v0[0x3];
    h = (y = p->v0[0x2]);
    vy = p->e1[1];
    best = (dx * dx) + (dz * dz);
    x = p->e1[0];
    z = p->e1[2];
    t = x - dx;
    d = t * t;
    t = z - dz;
    d += t * t;
    if (d < best) {
        h = vy + y;
        best = d;
    }
    x = p->e2[0];
    z = p->e2[2];
    t = x - dx;
    d = t * t;
    t = z - dz;
    d += t * t;
    vy = p->e2[1];
    if (d < best) {
        h = vy + y;
    }
    return h;
}
