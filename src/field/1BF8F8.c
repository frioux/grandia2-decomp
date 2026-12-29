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

/* draws a window's title bar, and the edge down its left side */
void MenuDrawWindowDivider(MenuWindow *window) {
    NJS_SPRITE sprite;
    Argb argb;
    Argb white;
    f32 right;
    s32 i;
    s32 count;
    s32 rows;

    argb.a = window->alpha;
    argb.b = 1.0f;
    argb.g = 1.0f;
    argb.r = 1.0f;
    njSetConstantMaterialFn(&argb);
    sprite.tlist = &gMsgTexList;
    sprite.tanim = gMenuWindowFrameAnim;
    sprite.ang = 0;
    sprite.p.z = 0.0f;
    right = window->width + 16.0f;
    if (window->width != 0) {
        sprite.sx = 1.0f;
        sprite.p.y = window->y - 16.0f;
        sprite.sy = 1.0f;
        count = window->width * 0.0625f;
        sprite.p.x = window->x - 16.0f;
        DrawSprite2D(&sprite, 17, window->pri + 0.01f + 1.1, 0x22);
        sprite.p.x = window->x + right - 16.0f;
        DrawSprite2D(&sprite, 16, window->pri + 0.01f + 1.1, 0x22);
        sprite.p.x = window->x;
        for (i = 0; i < count; i++) {
            DrawSprite2D(&sprite, 20, window->pri + 0.01f + 1.1, 0x22);
            sprite.p.x += 16.0f;
        }
        if (window->width % 16) {
            sprite.sy = 1.0f;
            sprite.sx = window->width % 16 * 0.0625f;
            DrawSprite2D(&sprite, 20, window->pri + 0.01f + 1.1, 0x22);
            sprite.p.x += 16.0f;
        }
    }
    if (window->height != 0) {
        sprite.p.x = window->x - 16.0f;
        sprite.p.y = window->y;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        rows = window->height * 0.0625f;
        for (i = 0; i < rows - 2; i++) {
            DrawSprite2D(&sprite, 21, window->pri + 0.01f + 1.1, 0x22);
            sprite.p.y += 16.0f;
        }
        if (window->height % 16) {
            sprite.sx = 1.0f;
            sprite.sy = window->height % 16 * 0.0625f;
            DrawSprite2D(&sprite, 21, window->pri + 0.01f + 1.1, 0x22);
            sprite.p.y += 16.0f;
        }
    }
    white.a = 1.0f;
    white.b = 1.0f;
    white.g = 1.0f;
    white.r = 1.0f;
    njSetConstantMaterialFn(&white);
}
