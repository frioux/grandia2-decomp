#include "common.h"
#include "field_draw.h"

typedef union {
    s32 all;
    struct {
        u8 b;
        u8 g;
        u8 r;
        u8 a;
    } c;
} Argb8;

extern volatile s32 gMenuFrame; /* the frame count */
extern s32 ColorFromHue(f32 hue);
extern void DrawPolygon2DScaled();

#define Hue(i) (((gMenuFrame + (i) * 0x20) % 128) * (1.0f / 128.0f) * 65536.0f)

/* a swaying, colour-cycling frame around a chosen thing */
void MenuDrawRainbowCursor(s32 width, s32 height, f32 x, f32 y) {
    NJS_POINT2COL poly;
    NJS_POINT2 points[4];
    Argb8 colors[4];
    u8 uv[0x10];
    Argb8 *colored;
    f32 left;
    f32 right;
    f32 top;
    f32 bottom;

    poly.p = points;
    poly.col = colors;
    poly.tex = uv;
    poly.num = 4;
    ((Argb8 *)poly.col)[0].all = ColorFromHue(Hue(0));
    ((Argb8 *)poly.col)[1].all = ColorFromHue(Hue(1));
    ((Argb8 *)poly.col)[2].all = ColorFromHue(Hue(2));
    ((Argb8 *)poly.col)[3].all = ColorFromHue(Hue(3));
    colored = poly.col;
    colored[3].c.a = 0xFF;
    colored[2].c.a = 0xFF;
    colored[1].c.a = 0xFF;
    colored[0].c.a = 0xFF;
    left = x - __builtin_fabsf(gMenuFrame % 16 - 16.0f);
    right = x + width + __builtin_fabsf(gMenuFrame % 16 - 16.0f);
    top = y - __builtin_fabsf(gMenuFrame % 16 - 16.0f) * 0.25f;
    bottom = y + height + __builtin_fabsf(gMenuFrame % 16 - 16.0f) * 0.25f;
    poly.p[0].y = poly.p[1].y = top;
    poly.p[1].x = poly.p[2].x = right;
    poly.p[0].x = poly.p[3].x = left;
    poly.p[2].y = poly.p[3].y = bottom;
    DrawPolygon2DScaled(&poly, 4, -6.0, 0x40);
}
