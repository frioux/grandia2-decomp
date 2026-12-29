#include "common.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

typedef struct Tri {
    s32 kind;
    Vec3 p0;
    Vec3 e1;
    Vec3 e2;
    Vec3 n;
    u8 pad34[0xC];
} Tri;

typedef struct TriList {
    s32 count;
    Tri items[1];
} TriList;

extern TriList *gMapPolyList;

void DbgDrawSphere(void *, s32, f32);
void DbgDrawTriangle(Vec3 *, Vec4 *, Vec4 *, u32);

/* Debug drawing of the listed triangles and three lines. */
void MapPolyDebugDraw(void *a, f32 la, void *b, void *c, f32 lb) {
    s32 i;
    s32 n = gMapPolyList->count;

    for (i = 0; i < n; i++) {
        Tri *t = &gMapPolyList->items[i];
        Vec4 u, v;

        u.x = t->p0.x + t->e1.x;
        u.y = t->p0.y + t->e1.y;
        u.z = t->p0.z + t->e1.z;
        v.x = t->p0.x + t->e2.x;
        v.y = t->p0.y + t->e2.y;
        v.z = t->p0.z + t->e2.z;
        DbgDrawTriangle(&t->p0, &u, &v, 0xFF606060);
    }
    DbgDrawSphere(a, 0xFFC00000, la);
    DbgDrawSphere(b, 0xFF00C0C0, lb);
    DbgDrawSphere(c, 0xFF0000C0, lb);
}
