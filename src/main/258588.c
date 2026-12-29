#include "common.h"

extern f32 thViewScreenMatrix[];

f32 thProjectDepth(f32 x, f32 y, f32 z) {
    f32 *m = thViewScreenMatrix;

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
extern s32 njDisplayOffsetX;
extern s32 njDisplayOffsetY;
extern u32 njDrawFlags;
extern u32 njQuadGbix;
extern u32 njQuadColor;
extern f32 thInvDepth2D(f32);
extern f32 thProjectDepth(f32, f32, f32);
extern s32 thTexMemListFind(s32);
extern void __th_PolygonEntry(s32, s32, void *, s32, s32);

void thDrawQuadTextureProjected(Rect *r, f32 depth) {
    Vertex v[2];
    s32 texture = 0;
    f32 ox = njDisplayOffsetX + 2048.0f;
    f32 oy;
    f32 z;
    s32 temp_new;
    if (((r->x0 + ox) < 0.0f) || ((r->x1 + ox) > 4095.9375f)) {
        return;
    }
    oy = njDisplayOffsetY + 2048.0f;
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
    z = thInvDepth2D(depth);
    v[0].z = z;
    v[0].u = r->u0;
    v[0].v = r->v0;
    v[0].color = njQuadColor;
    v[1].x = r->x1;
    v[1].y = r->y1;
    v[1].z = thProjectDepth(r->x0, r->y0, 1.0f / depth);
    v[1].u = r->u1;
    v[1].v = r->v1;
    v[1].color = njQuadColor;
    if (njQuadGbix != (-1)) {
        texture = thTexMemListFind(njQuadGbix);
    }
    temp_new = njDrawFlags & 2;
    if (texture != 0) {
        __th_PolygonEntry(texture, 4, v, 2, temp_new);
    }
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    f32 h;
    f32 dx;
    f32 dy;
    f32 unk1C;
    f32 u;
    f32 v;
    f32 uw;
    f32 vh;
    f32 uo;
    f32 vo;
} Sprite;

/* Draw a textured quad in screen coordinates, unless none of it shows. */
void njDrawQuadTextureEx(Sprite *s) {
    Vertex q[4];
    f32 ox = (f32)njDisplayOffsetX + 2048.0f;
    f32 x = s->x;
    f32 y = s->y;
    f32 x1 = x + s->w;
    f32 y1 = y + s->h;
    f32 x2 = x1 + s->dx;
    f32 y2 = y1 + s->dy;
    f32 oy;
    f32 z;
    s32 entry = 0;

    if (x + ox < 0.0f || x2 + ox > 4095.9375f) {
        return;
    }
    oy = (f32)njDisplayOffsetY + 2048.0f;
    if (y + oy < 0.0f || y2 + oy > 4095.9375f) {
        return;
    }
    if (x < 0.0f && x2 < 0.0f) {
        return;
    }
    if (y < 0.0f && y2 < 0.0f) {
        return;
    }
    if (x > 640.0f && x2 > 640.0f) {
        return;
    }
    if (y > 480.0f && y2 > 480.0f) {
        return;
    }
    z = thInvDepth2D(s->z);
    q[0].x = s->x;
    q[0].y = s->y;
    q[0].z = z;
    q[0].u = s->u;
    q[0].v = s->v;
    q[0].color = njQuadColor;
    q[1].x = s->x + s->w;
    q[1].y = s->y + s->h;
    q[1].z = z;
    q[1].u = s->u + s->uw;
    q[1].v = s->v + s->vh;
    q[1].color = njQuadColor;
    q[2].x = s->x + s->dx;
    q[2].y = s->y + s->dy;
    q[2].z = z;
    q[2].u = s->u + s->uo;
    q[2].v = s->v + s->vo;
    q[2].color = njQuadColor;
    q[3].x = s->x + s->w + s->dx;
    q[3].y = s->y + s->h + s->dy;
    q[3].z = z;
    q[3].u = s->u + s->uw + s->uo;
    q[3].v = s->v + s->vh + s->vo;
    q[3].color = njQuadColor;
    if (njQuadGbix != -1) {
        entry = thTexMemListFind(njQuadGbix);
    }
    if (entry != 0) {
        __th_PolygonEntry(entry, 10, q, 4, njDrawFlags & 2);
    }
}
