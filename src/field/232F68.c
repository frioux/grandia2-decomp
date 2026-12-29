#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} DbgVec3;

typedef struct {
    DbgVec3 *verts;
    s32 *colors;
    void *tex;
    s32 count;
} DbgPoints;

typedef struct {
    s32 colors[4];
    DbgVec3 verts[4];
} DbgTriangleWork;

extern DbgTriangleWork *gFieldWorkBuffer;

void DbgDrawTriangle(DbgVec3 *a, DbgVec3 *b, DbgVec3 *c, s32 color) {
    DbgPoints prim;
    DbgTriangleWork *work = gFieldWorkBuffer;

    work->colors[0] = color;
    work->colors[1] = color;
    work->colors[2] = color;
    work->colors[3] = color;
    prim.count = 4;
    prim.verts = work->verts;
    prim.colors = work->colors;
    prim.tex = NULL;
    work->verts[0].x = a->x;
    work->verts[0].y = a->y;
    work->verts[0].z = a->z;
    work->verts[1].x = b->x;
    work->verts[1].y = b->y;
    work->verts[1].z = b->z;
    work->verts[2].x = c->x;
    work->verts[2].y = c->y;
    work->verts[2].z = c->z;
    work->verts[3].x = a->x;
    work->verts[3].y = a->y;
    work->verts[3].z = a->z;
    ((void (*)(DbgPoints *, s32, s32)) *(s32 *) njDrawLine3DSlot)(&prim, 3, 2);
}
