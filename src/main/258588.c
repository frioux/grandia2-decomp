#include "common.h"

extern f32 D_002E7668[];

f32 func_00258588(f32 x, f32 y, f32 z) {
    f32 *m = D_002E7668;

    return (m[2] * x + m[6] * y + m[10] * z + m[14]) / (m[3] * x + m[7] * y + m[11] * z + m[15]);
}

typedef struct  {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} Rect;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} Vertex;
extern s32 D_002E7184;
extern s32 D_002E7188;
extern u32 D_002E74F8;
extern u32 D_002E74FC;
extern u32 D_002E7500;
extern f32 func_0026A9B8(f32);
extern f32 func_00258588(f32, f32, f32);
extern s32 func_00273410(s32);
extern void __th_PolygonEntry(s32, s32, void *, s32, s32);

void func_002585F8(Rect *r, f32 depth) {
    Vertex v[2];
    s32 texture = 0;
    f32 ox = D_002E7184 + 2048.0f;
    f32 oy;
    f32 z;
    s32 temp_new;
    if (((r->x0 + ox) < 0.0f) || ((r->x1 + ox) > 4095.9375f)) {
        return;
    }
    oy = D_002E7188 + 2048.0f;
    if (((r->y0 + oy) < 0.0f) || ((r->y1 + oy) > 4095.9375f)) {
        return;
    }
    if ((r->x0 < 0.0f) && (r->x1 < 0.0f)) {
        return;
    }
    if ((r->y0 < 0.0f) && (r->y1 < 0.0f)) {
        return;
    }
    if ((r->x0 > 640.0f) && (r->x1 > 640.0f)) {
        return;
    }
    if ((r->y0 > 480.0f) && (r->y1 > 480.0f)) {
        return;
    }
    v[0].x = r->x0;
    v[0].y = r->y0;
    z = func_0026A9B8(depth);
    v[0].z = z;
    v[0].u = r->u0;
    v[0].v = r->v0;
    v[0].color = D_002E7500;
    v[1].x = r->x1;
    v[1].y = r->y1;
    v[1].z = func_00258588(r->x0, r->y0, 1.0f / depth);
    v[1].u = r->u1;
    v[1].v = r->v1;
    v[1].color = D_002E7500;
    if (D_002E74FC != (-1)) {
        texture = func_00273410(D_002E74FC);
    }
    temp_new = D_002E74F8 & 2;
    if (texture != 0) {
        __th_PolygonEntry(texture, 4, v, 2, temp_new);
    }
}
