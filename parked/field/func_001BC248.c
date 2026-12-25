/* 24 bytes long: the disc does not repeat the `alpha *= 1.0` conversions. */
#include "common.h"
#include "field_draw.h"

typedef struct {
    f32 x, y, width, height;
    u32 color[4];
} Gradient;

extern void func_001BE0B8(NJS_POINT2COL *poly, s32 n, f32 pri, u32 attr);

void func_001BC248(Gradient *gradient) {
    Gradient g = *gradient;
    NJS_POINT2COL poly;
    NJS_POINT2 p[4];
    u32 col[4];
    u32 tex[4];

    poly.p = p;
    poly.col = col;
    poly.tex = tex;
    poly.num = 4;
    col[0] = g.color[0];
    col[1] = g.color[1];
    ((u32 *)poly.col)[2] = g.color[2];
    ((u32 *)poly.col)[3] = g.color[3];
    ((u8 *)poly.col)[3] *= 1.0;
    ((u8 *)poly.col)[7] *= 1.0;
    ((u8 *)poly.col)[11] *= 1.0;
    ((u8 *)poly.col)[15] *= 1.0;
    poly.p[0].x = g.x;
    poly.p[0].y = g.y;
    poly.p[1].x = g.x + g.width;
    poly.p[1].y = g.y;
    poly.p[2].x = g.x;
    poly.p[2].y = g.y + g.height;
    poly.p[3].x = g.x + g.width;
    poly.p[3].y = g.y + g.height;
    func_001BE0B8(&poly, 2, -15.9f, 0x62);
}
