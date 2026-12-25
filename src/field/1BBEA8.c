#include "common.h"
#include "field_draw.h"

typedef union {
    s32 all;
    u8 c[4];
} Argb8;

static inline void InitPoly(NJS_POINT2COL *poly, NJS_POINT2 *p, void *col, void *tex) {
    poly->p = p;
    poly->col = col;
    poly->num = 4;
    poly->tex = tex;
}

/* the green bar behind a chosen line */
void func_001BBEA8(s32 width, s32 height, f32 x, f32 y) {
    NJS_POINT2COL poly;
    NJS_POINT2 points[4];
    Argb8 colors[4];
    u32 uv[4];
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;

    InitPoly(&poly, points, colors, uv);
    ((Argb8 *)poly.col)[0].all = 0x8010D010;
    ((Argb8 *)poly.col)[1].all = 0x8010D010;
    ((Argb8 *)poly.col)[2].all = 0x801080A0;
    ((Argb8 *)poly.col)[3].all = 0x801080A0;
    right = x + width;
    bottom = y + height;
    x -= 0.0f;
    y += 0.0f;
    poly.p[0].x = poly.p[3].x = x;
    poly.p[1].x = poly.p[2].x = right;
    poly.p[0].y = poly.p[1].y = y;
    poly.p[2].y = poly.p[3].y = bottom;
    (*(void (**)(NJS_POINT2COL *, s32, f32, u32))0x1005E8)(&poly, 4, -16.1f, 0x60);
}
