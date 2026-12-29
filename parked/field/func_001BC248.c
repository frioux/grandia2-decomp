/* Score 687: the disc reads the corner pointer before the second and third floats; the vertex stores
   are ordered differently. */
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

extern void DrawTriangle2DScaled(NJS_POINT2COL *poly, s32 n, f32 pri, u32 attr);

void MenuDrawGradientBox(Gradient *gradient) {
    Gradient g = *gradient;
    NJS_POINT2COL poly;
    NJS_POINT2 p[4];
    Argb8 col[4];
    u32 tex[4];
    f32 x;
    f32 y;
    f32 r;
    f32 b;
    u32 temp;
    poly.col = col;
    poly.p = p;
    poly.tex = tex;
    poly.num = 4;
    ((Argb8 *) poly.col)[0].all = g.color[0];
    ((Argb8 *) poly.col)[1].all = g.color[1];
    temp = g.color[3];
    ((Argb8 *) poly.col)[2].all = g.color[2];
    ((Argb8 *) poly.col)[3].all = temp;
    ((u8 *) poly.col)[3] *= 1.0;
    ((u8 *) poly.col)[7] *= 1.0;
    ((u8 *) poly.col)[11] *= 1.0;
    ((u8 *) poly.col)[15] *= 1.0;
    x = g.x;
    y = g.y;
    r = g.width + x;
    b = y + g.height;
    poly.p[0].y = poly.p[1].y = y;
    poly.p[1].x = poly.p[3].x = r;
    poly.p[2].y = poly.p[3].y = b;
    poly.p[0].x = poly.p[2].x = x;
    DrawTriangle2DScaled(&poly, 2, -15.9f, 0x62);
}
