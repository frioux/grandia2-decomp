#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef union {
    s32 all;
    u8 c[4];
} Argb8;

extern s32 gMenuFrame;
extern u32 ColorFromHue(f32 t);
extern void DrawPolygon2DScaled(NJS_POINT2COL *poly, s32 n, s32 attr, f32 pri);

static inline void InitPoly(NJS_POINT2COL *poly, NJS_POINT2 *p, void *col, void *tex) {
    poly->p = p;
    poly->col = col;
    poly->num = 4;
    poly->tex = tex;
}

/* the green bar behind a chosen line */
void MenuDrawHighlightBar(s32 width, s32 height, f32 x, f32 y) {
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
    njDrawPolygon2D(&poly, 4, -16.1f, 0x60);
}

void MenuDrawRainbowCursor(s32 w, s32 h, f32 x, f32 y) {
    NJS_POINT2COL poly;
    NJS_POINT2 p[4];
    Argb8 col[4];
    u32 tex[4];
    f32 d;

    poly.p = p;
    poly.col = col;
    poly.tex = tex;
    poly.num = 4;
    ((Argb8 *)poly.col)[0].all = ColorFromHue((gMenuFrame % 128) * (1.0f / 128) * 65536.0f);
    ((Argb8 *)poly.col)[1].all = ColorFromHue(((gMenuFrame + 0x20) % 128) * (1.0f / 128) * 65536.0f);
    ((Argb8 *)poly.col)[2].all = ColorFromHue(((gMenuFrame + 0x40) % 128) * (1.0f / 128) * 65536.0f);
    ((Argb8 *)poly.col)[3].all = ColorFromHue(((gMenuFrame + 0x60) % 128) * (1.0f / 128) * 65536.0f);
    {
        Argb8 *c = (Argb8 *)poly.col;

        c[3].c[3] = 0xFF;
        c[2].c[3] = 0xFF;
        c[1].c[3] = 0xFF;
        c[0].c[3] = 0xFF;
    }
    d = __builtin_fabsf((gMenuFrame % 16) - 16.0f);
    poly.p[0].x = poly.p[3].x = x - d;
    poly.p[1].x = poly.p[2].x = x + w + d;
    poly.p[0].y = poly.p[1].y = y - d * 0.25f;
    poly.p[2].y = poly.p[3].y = y + h + d * 0.25f;
    DrawPolygon2DScaled(&poly, 4, 0x40, -6.0f);
}
