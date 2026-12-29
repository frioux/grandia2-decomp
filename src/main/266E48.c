#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct  {
    u8 r;
    u8 g;
    u8 b;
    u8 pad : 1;
    u8 a : 7;
} C;
typedef struct  {
    Vec *pos;
    u32 *color;
    s16 *uv;
} S;
typedef struct  {
    Vec pos;
    f32 u;
    u8 pad[0xC];
    f32 v;
    f32 r;
    f32 g;
    f32 b;
    f32 a;
} D;

void thPolygon3DSetVertex(D *d, S *s, s32 i) {

    f32 alpha;
    d->pos.x = s->pos[i].x;
    d->pos.y = s->pos[i].y;
    d->pos.z = s->pos[i].z;
    d->u = s->uv[i * 2] * 0.0039215697f;
    d->v = s->uv[(i * 2) + 1] * 0.0039215697f;
    d->r = ((u8 *) (&s->color[i]))[2] * 0.0039215697f;
    alpha = 1.0f / 128.0f;
    d->g = ((u8 *) (&s->color[i]))[1] * 0.0039215697f;
    d->b = ((u8 *) (&s->color[i]))[0] * 0.0039215697f;
    do {
    } while (0); /* needed to match: it keeps the two sides apart */
    d->a = ((s32) (s->color[i] >> 25)) * alpha;
}
