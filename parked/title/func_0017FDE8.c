/* score 47: registers for the alpha scaling and the order of the last four stores */
#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef union {
    u32 color;
    struct {
        u8 b, g, r, a;
    } argb;
} Color;

typedef struct {
    f32 a, r, g, b;
} Argb;

typedef struct {
    NJS_POINT2 *p;
    Color *col;
    NJS_POINT2 *tex;
    u32 num;
} Quad;

extern NJS_TEXLIST titleCardTexList;
extern NJS_TEXANIM gMenuWindowTexAnims;
extern void DrawTriangle2DScaled(Quad *, s32, s32, Color *, f32);
extern void DrawSprite2D(NJS_SPRITE *, s32, f32, u32);

#define njSetConstantMaterialFn (*(void (**)(Argb *))njSetConstantMaterialSlot)

typedef struct {
    s32 unk0;
    s32 w;
    s32 h;
    f32 x;
    f32 y;
    f32 alpha;
    f32 pri;
} Window;

void MenuDrawWindow(Window *win, s32 kind) {
    Quad p2c;
    NJS_POINT2 points[4];
    Color col[4];
    NJS_POINT2 uv[2];
    NJS_SPRITE sprite;
    Argb argb;
    Argb white;
    f32 w;
    f32 h;

    p2c.p = points;
    p2c.col = col;
    p2c.tex = uv;
    p2c.num = 4;
    if (kind == 0) {
        p2c.col[0].color = 0x80000040;
        p2c.col[1].color = 0x80000040;
        p2c.col[2].color = 0x80004040;
        p2c.col[3].color = 0x80004040;
    } else {
        p2c.col[0].color = 0x80002000;
        p2c.col[1].color = 0x80002000;
        p2c.col[2].color = 0x8040A020;
        p2c.col[3].color = 0x8040A020;
    }
    p2c.col[0].argb.a = p2c.col[0].argb.a * win->alpha;
    p2c.col[1].argb.a = p2c.col[1].argb.a * win->alpha;
    p2c.col[2].argb.a = p2c.col[2].argb.a * win->alpha;
    p2c.col[3].argb.a = p2c.col[3].argb.a * win->alpha;
    p2c.p[0].x = p2c.p[2].x = win->x;
    p2c.p[0].y = p2c.p[1].y = win->y;
    p2c.p[1].x = p2c.p[3].x = win->x + win->w;
    p2c.p[2].y = p2c.p[3].y = win->y + win->h;
    DrawTriangle2DScaled(&p2c, 2, 0x62, col, win->pri + 0.01f - 2.0f);
    argb.a = win->alpha;
    argb.r = argb.g = argb.b = 1.0f;
    njSetConstantMaterialFn(&argb);
    w = win->w + 16.0f;
    h = win->h + 16.0f;
    sprite.ang = 0;
    sprite.tlist = &titleCardTexList;
    sprite.tanim = &gMenuWindowTexAnims;
    sprite.p.x = win->x - 16.0f;
    sprite.p.y = win->y - 16.0f;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0;
    DrawSprite2D(&sprite, 0, win->pri + 0.01f, 0x22);
    sprite.p.x += 16.0f;
    DrawSprite2D(&sprite, 8, win->pri + 0.01f, 0x22);
    sprite.p.x -= 16.0f;
    sprite.p.y += 16.0f;
    DrawSprite2D(&sprite, 9, win->pri + 0.01f, 0x22);
    sprite.p.y -= 16.0f;
    sprite.p.x += w;
    DrawSprite2D(&sprite, 1, win->pri + 0.01f, 0x22);
    sprite.p.x -= 16.0f;
    DrawSprite2D(&sprite, 0xA, win->pri + 0.01f, 0x22);
    sprite.p.x += 16.0f;
    sprite.p.y += 16.0f;
    DrawSprite2D(&sprite, 0xB, win->pri + 0.01f, 0x22);
    sprite.p.y -= 16.0f;
    sprite.p.y += h;
    DrawSprite2D(&sprite, 3, win->pri + 0.01f, 0x22);
    sprite.p.x -= 16.0f;
    DrawSprite2D(&sprite, 0xE, win->pri + 0.01f, 0x22);
    sprite.p.x += 16.0f;
    sprite.p.y -= 16.0f;
    DrawSprite2D(&sprite, 0xF, win->pri + 0.01f, 0x22);
    sprite.p.y += 16.0f;
    sprite.p.x -= w;
    DrawSprite2D(&sprite, 2, win->pri + 0.01f, 0x22);
    sprite.p.x += 16.0f;
    DrawSprite2D(&sprite, 0xC, win->pri + 0.01f, 0x22);
    sprite.p.x -= 16.0f;
    sprite.p.y -= 16.0f;
    DrawSprite2D(&sprite, 0xD, win->pri + 0.01f, 0x22);
    sprite.sy = 1.0f;
    sprite.p.x = win->x + 16.0f;
    sprite.p.y = win->y - 16.0f;
    sprite.sx = (s32)(win->w * 0.0625f) - 1;
    DrawSprite2D(&sprite, 4, win->pri + 0.01f, 0x22);
    sprite.p.y += h;
    DrawSprite2D(&sprite, 5, win->pri + 0.01f, 0x22);
    if (win->w % 16) {
        sprite.sy = 1.0f;
        sprite.p.y = win->y - 16.0f;
        sprite.sx = (win->w % 16) * 0.0625f;
        DrawSprite2D(&sprite, 4, win->pri + 0.01f, 0x22);
        sprite.p.y += h;
        DrawSprite2D(&sprite, 5, win->pri + 0.01f, 0x22);
        sprite.p.x += 16.0f;
    }
    sprite.sx = 1.0f;
    sprite.p.y = win->y + 16.0f;
    sprite.p.x = win->x - 16.0f;
    sprite.sy = (s32)(win->h * 0.0625f) - 1;
    DrawSprite2D(&sprite, 6, win->pri + 0.01f, 0x22);
    sprite.p.x += w;
    DrawSprite2D(&sprite, 7, win->pri + 0.01f, 0x22);
    if (win->h % 16) {
        sprite.sx = 1.0f;
        sprite.p.x = win->x - 16.0f;
        sprite.sy = (win->h % 16) * 0.0625f;
        DrawSprite2D(&sprite, 6, win->pri + 0.01f, 0x22);
        sprite.p.x += w;
        DrawSprite2D(&sprite, 7, win->pri + 0.01f, 0x22);
        sprite.p.y += 16.0f;
    }
    white.r = white.a = 1.0f;
    white.b = white.g = 1.0f;
    njSetConstantMaterialFn(&white);
}
