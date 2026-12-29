#include "common.h"
#include "field_draw.h"

typedef union {
    u32 all;
    u8 c[4];
} Argb8;

typedef struct {
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    Argb8 colors[4];
} Gradient;

extern void DrawTriangle2DScaled(NJS_POINT2COL *poly, s32 n, f32 pri, u32 attr);

/* a rectangle with a colour in each corner */
void MenuDrawGradientBox(const Gradient box) {
    NJS_POINT2COL poly;
    NJS_POINT2 points[4];
    Argb8 colors[4];
    u32 uv[4];

    poly.col = colors;
    poly.p = points;
    poly.tex = uv;
    poly.num = 4;
    ((Argb8 *)poly.col)[0] = box.colors[0];
    ((Argb8 *)poly.col)[1] = box.colors[1];
    ((Argb8 *)poly.col)[2] = box.colors[2];
    ((Argb8 *)poly.col)[3] = box.colors[3];
    ((Argb8 *)poly.col)[0].c[3] *= 1.0;
    ((Argb8 *)poly.col)[1].c[3] *= 1.0;
    ((Argb8 *)poly.col)[2].c[3] *= 1.0;
    ((Argb8 *)poly.col)[3].c[3] *= 1.0;
    poly.p[0].x = poly.p[2].x = box.x;
    poly.p[0].y = poly.p[1].y = box.y;
    poly.p[1].x = poly.p[3].x = poly.p[0].x + box.width;
    poly.p[2].y = poly.p[3].y = poly.p[0].y + box.height;
    DrawTriangle2DScaled(&poly, 2, -15.9f, 0x62);
}
