/* Score 597, 8 bytes short: colour loads and the rectangle's stores are scheduled differently. The colours go through a union (that brings the disc's reloads of poly.col). */
#include "common.h"
#include "field_draw.h"

typedef union {
    u32 all;
    u8 c[4];
} Argb8;

typedef struct {
    f32 x, y, width, height;
    u32 color[4];
} Gradient;

extern void func_001BE0B8(NJS_POINT2COL *poly, s32 n, f32 pri, u32 attr);

static inline void InitPoly(NJS_POINT2COL *poly, void *p, void *col, void *tex) {
    poly->p = p;
    poly->col = col;
    poly->tex = tex;
    poly->num = 4;
}

static inline void SetColors(NJS_POINT2COL *poly, u32 a, u32 b, u32 c, u32 d) {
    ((u32 *)poly->col)[0] = a;
    ((u32 *)poly->col)[1] = b;
    ((u32 *)poly->col)[2] = c;
    ((u32 *)poly->col)[3] = d;
}

static inline void CopyColors(u32 *dst, u32 *src) {
    s32 i;

    for (i = 0; i < 4; i++) {
        dst[i] = src[i];
    }
}

void func_001BC248(Gradient *gradient) {
    Gradient g = *gradient;
    NJS_POINT2COL poly;
    NJS_POINT2 p[4];
    Argb8 col[4];
    u32 tex[4];
    f32 x;
    f32 y;
    f32 r;
    f32 b;
    s32 temp_new;
    poly.col = col;
    poly.p = p;
    poly.tex = tex;
    poly.num = 4;
    ((Argb8 *) poly.col)[0].all = g.color[0];
    ((Argb8 *) poly.col)[1].all = g.color[1];
    temp_new = g.color[3];
    ((Argb8 *) poly.col)[2].all = g.color[2];
    ((Argb8 *) poly.col)[3].all = temp_new;
    ((u8 *) poly.col)[3] *= 1.0;
    ((u8 *) poly.col)[7] *= 1.0;
    ((u8 *) poly.col)[11] *= 1.0;
    ((u8 *) poly.col)[15] *= 1.0;
    x = g.x;
    y = g.y;
    r = g.width + x;
    b = y + g.height;
    do {
    }
    while (0);
    poly.p[0].y = (poly.p[1].y = y);
    poly.p[1].x = (poly.p[3].x = r);
    poly.p[2].y = (poly.p[3].y = b);
    poly.p[0x2].x = (poly.p[2].x = x);
    func_001BE0B8(&poly, 2, -15.9f, 0x62);
}
