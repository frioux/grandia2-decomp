/* 12 bytes short: the order in which the pointers and conversions are set up. */
#include "common.h"
#include "field_draw.h"

void func_001BBEA8(s32 w, s32 h, f32 x, f32 y) {
    NJS_POINT2COL poly;
    NJS_POINT2 p[4];
    u32 col[4];
    u32 tex[4];
    f32 right;
    f32 bottom;

    col[0] = 0x8010D010;
    poly.p = p;
    poly.col = col;
    poly.tex = tex;
    poly.num = 4;
    col[1] = 0x8010D010;
    ((u32 *)poly.col)[2] = 0x801080A0;
    ((u32 *)poly.col)[3] = 0x801080A0;
    right = x + w;
    bottom = y + h;
    x -= 0.0f;
    y += 0.0f;
    poly.p[0].x = x;
    poly.p[0].y = y;
    poly.p[1].x = right;
    poly.p[1].y = y;
    poly.p[2].x = right;
    poly.p[2].y = bottom;
    poly.p[3].x = x;
    poly.p[3].y = bottom;
    (*(void (**)(NJS_POINT2COL *, s32, f32, u32))0x1005E8)(&poly, 4, -16.1f, 0x60);
}
