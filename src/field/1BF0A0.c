#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    f32 a;
    f32 r;
    f32 g;
    f32 b;
} Argb;

typedef union {
    u32 argb;
    struct {
        u8 b;
        u8 g;
        u8 r;
        u8 a;
    } c;
} Color;

#define njSetConstantMaterialFn (*(void (**)(Argb *))njSetConstantMaterialSlot)

extern NJS_TEXLIST gMsgTexList;
extern NJS_TEXANIM gMenuWindowFrameAnim[];
extern void DrawTriangle2DScaled(NJS_POINT2COL *poly, s32 n, f32 pri, u32 attr);

/* draws a window: the shaded square and the frame round it, in one of two colours */
void MenuDrawWindow(MenuWindow *window, s32 style) {
    NJS_POINT2COL poly;
    NJS_POINT2 points[4];
    Color colors[4];
    u8 uv[0x10];
    NJS_SPRITE sprite;
    Argb argb;
    Argb white;
    f32 right;
    f32 bottom;

    poly.p = points;
    poly.col = colors;
    poly.tex = uv;
    poly.num = 4;
    if (style == 0) {
        ((Color *)poly.col)[0].argb = 0x80000040;
        ((Color *)poly.col)[1].argb = 0x80000040;
        ((Color *)poly.col)[2].argb = 0x80004040;
        ((Color *)poly.col)[3].argb = 0x80004040;
    } else {
        ((Color *)poly.col)[0].argb = 0x80002000;
        ((Color *)poly.col)[1].argb = 0x80002000;
        ((Color *)poly.col)[2].argb = 0x8040A020;
        ((Color *)poly.col)[3].argb = 0x8040A020;
    }
    ((Color *)poly.col)[0].c.a *= window->alpha;
    ((Color *)poly.col)[1].c.a *= window->alpha;
    ((Color *)poly.col)[2].c.a *= window->alpha;
    ((Color *)poly.col)[3].c.a *= window->alpha;
    poly.p[0].x = poly.p[2].x = window->x;
    poly.p[0].y = poly.p[1].y = window->y;
    poly.p[1].x = poly.p[3].x = window->x + window->width;
    poly.p[2].y = poly.p[3].y = window->y + window->height;
    DrawTriangle2DScaled(&poly, 2, window->pri + 0.01f - 2.0f, 0x62);
    argb.a = window->alpha;
    argb.b = 1.0f;
    argb.g = 1.0f;
    argb.r = 1.0f;
    njSetConstantMaterialFn(&argb);
    sprite.tlist = &gMsgTexList;
    sprite.tanim = gMenuWindowFrameAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    right = window->width + 16.0f;
    bottom = window->height + 16.0f;
    sprite.p.x = window->x - 16.0f;
    sprite.p.y = window->y - 16.0f;
    DrawSprite2D(&sprite, 0, window->pri + 0.01f, 0x22);
    sprite.p.x += 16.0f;
    DrawSprite2D(&sprite, 8, window->pri + 0.01f, 0x22);
    sprite.p.x -= 16.0f;
    sprite.p.y += 16.0f;
    DrawSprite2D(&sprite, 9, window->pri + 0.01f, 0x22);
    sprite.p.y -= 16.0f;
    sprite.p.x += right;
    DrawSprite2D(&sprite, 1, window->pri + 0.01f, 0x22);
    sprite.p.x -= 16.0f;
    DrawSprite2D(&sprite, 10, window->pri + 0.01f, 0x22);
    sprite.p.x += 16.0f;
    sprite.p.y += 16.0f;
    DrawSprite2D(&sprite, 11, window->pri + 0.01f, 0x22);
    sprite.p.y -= 16.0f;
    sprite.p.y += bottom;
    DrawSprite2D(&sprite, 3, window->pri + 0.01f, 0x22);
    sprite.p.x -= 16.0f;
    DrawSprite2D(&sprite, 14, window->pri + 0.01f, 0x22);
    sprite.p.x += 16.0f;
    sprite.p.y -= 16.0f;
    DrawSprite2D(&sprite, 15, window->pri + 0.01f, 0x22);
    sprite.p.y += 16.0f;
    sprite.p.x -= right;
    DrawSprite2D(&sprite, 2, window->pri + 0.01f, 0x22);
    sprite.p.x += 16.0f;
    DrawSprite2D(&sprite, 12, window->pri + 0.01f, 0x22);
    sprite.p.x -= 16.0f;
    sprite.p.y -= 16.0f;
    DrawSprite2D(&sprite, 13, window->pri + 0.01f, 0x22);

    sprite.p.x = window->x + 16.0f;
    sprite.sx = (s32)(window->width * 0.0625f) - 1;
    sprite.sy = 1.0f;
    sprite.p.y = window->y - 16.0f;
    DrawSprite2D(&sprite, 4, window->pri + 0.01f, 0x22);
    sprite.p.y += bottom;
    DrawSprite2D(&sprite, 5, window->pri + 0.01f, 0x22);
    if (window->width % 16) {
        sprite.p.y = window->y - 16.0f;
        sprite.sy = 1.0f;
        sprite.sx = window->width % 16 * 0.0625f;
        DrawSprite2D(&sprite, 4, window->pri + 0.01f, 0x22);
        sprite.p.y += bottom;
        DrawSprite2D(&sprite, 5, window->pri + 0.01f, 0x22);
        sprite.p.x += 16.0f;
    }

    sprite.p.y = window->y + 16.0f;
    sprite.sy = (s32)(window->height * 0.0625f) - 1;
    sprite.sx = 1.0f;
    sprite.p.x = window->x - 16.0f;
    DrawSprite2D(&sprite, 6, window->pri + 0.01f, 0x22);
    sprite.p.x += right;
    DrawSprite2D(&sprite, 7, window->pri + 0.01f, 0x22);
    if (window->height % 16) {
        sprite.p.x = window->x - 16.0f;
        sprite.sx = 1.0f;
        sprite.sy = window->height % 16 * 0.0625f;
        DrawSprite2D(&sprite, 6, window->pri + 0.01f, 0x22);
        sprite.p.x += right;
        DrawSprite2D(&sprite, 7, window->pri + 0.01f, 0x22);
        sprite.p.y += 16.0f;
    }

    white.a = 1.0f;
    white.b = 1.0f;
    white.g = 1.0f;
    white.r = 1.0f;
    njSetConstantMaterialFn(&white);
}
