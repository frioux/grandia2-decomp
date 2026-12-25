/* 16 bytes short (dptoul now named): the disc reloads poly.col after the second
 * colour is stored, ours keeps the array address in a register. */
#include "common.h"
#include "field_draw.h"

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
    u32 col[4];
    u32 tex[4];

    poly.col = col;
    poly.tex = tex;
    poly.p = p;
    poly.num = 4;
    SetColors(&poly, g.color[0], g.color[1], g.color[2], g.color[3]);
    ((u8 *)poly.col)[3] *= 1.0;
    ((u8 *)poly.col)[7] *= 1.0;
    ((u8 *)poly.col)[11] *= 1.0;
    ((u8 *)poly.col)[15] *= 1.0;
    {
        NJS_POINT2 *pt = poly.p;
        f32 x = g.x;
        f32 y = g.y;
        f32 r = x + g.width;
        f32 b = y + g.height;

        pt[0].x = x;
        pt[0].y = y;
        pt[1].x = r;
        pt[1].y = y;
        pt[2].x = x;
        pt[2].y = b;
        pt[3].x = r;
        pt[3].y = b;
    }
    func_001BE0B8(&poly, 2, -15.9f, 0x62);
}
